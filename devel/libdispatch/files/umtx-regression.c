#include <dlfcn.h>
#include <errno.h>
#include <limits.h>
#include <string.h>
#include <pthread.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

typedef void *(*group_create_fn)(void);
typedef void (*group_change_fn)(void *);
typedef long (*group_wait_fn)(void *, uint64_t);
typedef uint64_t (*dispatch_time_fn)(uint64_t, int64_t);
typedef void (*dispatch_release_fn)(void *);
static group_wait_fn group_wait;
static atomic_int ready;
static void *group;
static void *waiter(void *unused) {
    (void)unused;
    atomic_fetch_add(&ready, 1);
    return (void *)(uintptr_t)(group_wait(group, UINT64_MAX) != 0);
}
static volatile sig_atomic_t signals_seen;
static void wake_signal(int sig) { (void)sig; signals_seen++; }
static void pause_ms(long ms) {
    struct timespec ts = { .tv_sec = ms / 1000, .tv_nsec = (ms % 1000) * 1000000 };
    while (nanosleep(&ts, &ts) != 0 && errno == EINTR) { }
}
int main(int argc, char **argv) {
    if (argc != 2) return 2;
    alarm(30);
    void *handle = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
    if (!handle) { fprintf(stderr, "eager dlopen: %s\n", dlerror()); return 1; }
    group_create_fn create = (group_create_fn)dlsym(handle, "dispatch_group_create");
    group_change_fn enter = (group_change_fn)dlsym(handle, "dispatch_group_enter");
    group_change_fn leave = (group_change_fn)dlsym(handle, "dispatch_group_leave");
    group_wait = (group_wait_fn)dlsym(handle, "dispatch_group_wait");
    dispatch_time_fn timefn = (dispatch_time_fn)dlsym(handle, "dispatch_time");
    dispatch_release_fn releasefn = (dispatch_release_fn)dlsym(handle, "dispatch_release");
    if (!create || !enter || !leave || !group_wait || !timefn || !releasefn) return 3;
    Dl_info info; char expected[PATH_MAX], actual[PATH_MAX];
    if (!dladdr((void *)create, &info) || !realpath(argv[1], expected) || !realpath(info.dli_fname, actual) || strcmp(expected, actual)) { fprintf(stderr, "wrong dispatch library loaded\n"); return 11; }
    printf("loaded %s\n", actual);
    group = create();
    if (!group || group_wait(group, 0) != 0) return 4;
    enter(group);
    if (group_wait(group, 0) == 0) return 15;
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    if (group_wait(group, timefn(0, 30000000)) == 0) return 5;
    clock_gettime(CLOCK_MONOTONIC, &end);
    long long elapsed = (end.tv_sec - start.tv_sec) * 1000000000LL + end.tv_nsec - start.tv_nsec;
    if (elapsed < 10000000LL || elapsed > 3000000000LL) { fprintf(stderr, "timeout elapsed %lld ns\n", elapsed); return 6; }
    leave(group);
    struct sigaction sa = {0}; sa.sa_handler = wake_signal; sigemptyset(&sa.sa_mask); sigaction(SIGUSR1, &sa, NULL);
    for (int round = 0; round < 20; round++) {
        pthread_t threads[8];
        atomic_store(&ready, 0);
        enter(group);
        for (int i = 0; i < 8; i++) if (pthread_create(&threads[i], NULL, waiter, NULL)) return 7;
        while (atomic_load(&ready) != 8) pause_ms(1);
        pause_ms(20);
        if (pthread_kill(threads[0], SIGUSR1)) return 8;
        pause_ms(5);
        leave(group);
        for (int i = 0; i < 8; i++) { void *result; if (pthread_join(threads[i], &result) || result) return 9; }
        if (group_wait(group, 0) != 0) return 10;
    }
    if (signals_seen == 0) return 12;
    for (int round = 0; round < 500; round++) {
        pthread_t thread; atomic_store(&ready, 0); enter(group);
        if (pthread_create(&thread, NULL, waiter, NULL)) return 13;
        leave(group);
        void *result; if (pthread_join(thread, &result) || result) return 14;
    }
    releasefn(group);
    dlclose(handle);
    puts("eager load, timeout, interrupted wait, 160 multi-waiter wakeups, and 500 immediate-leave races passed");
    return 0;
}

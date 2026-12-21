# $MidnightBSD: mports/Tools/magus/bless/Makefile,v 1.1 2011/02/26 00:35:59 laffer1 Exp $
CC=c++
CFLAGS= -Wall -O2 -I/usr/include/private/ucl -I/usr/local/include -std=c++20
LDFLAGS=-L/usr/local/lib/ -lpqxx -lpq -lsqlite3 -lprivateucl -lmd -pthread
DESTDIR=
PREFIX=	/usr/local
# compress signs index.db.zst with this PEM secret key (mport.sign -G makes one)
MPORT_SIGN?=	/usr/libexec/mport.sign
SIGNKEY?=

all: clean magus

magus: magus-bless.cxx
	${CC} ${CFLAGS} ${LDFLAGS} -o magus-bless magus-bless.cxx

install: magus
	install -m 750 -u root -g wheel magus-bless ${DESTDIR}${PREFIX}

clean:
	rm -f *.o magus-bless

compress:
	@if [ -z "${SIGNKEY}" ]; then \
		echo "Set SIGNKEY to the index signing key: make compress SIGNKEY=/path/to/key" >&2; \
		exit 1; \
	fi
	@if [ ! -x "${MPORT_SIGN}" ]; then \
		echo "${MPORT_SIGN} not found: install an mport with mport.sign or set MPORT_SIGN" >&2; \
		exit 1; \
	fi
	zstd index.db
	sha256 index.db.zst > index.db.zst.sha256
	${MPORT_SIGN} -S -s ${SIGNKEY} -m index.db.zst
	bzip2 index.db

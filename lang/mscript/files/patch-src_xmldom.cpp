--- src/xmldom.cpp.orig	2027-01-02 14:03:18.302021000 -0500
+++ src/xmldom.cpp	2027-01-02 14:03:18.303455000 -0500
@@ -792,9 +792,9 @@
         enum XML_Error ec = XML_GetErrorCode(p);
         docObj.parseError->props["errorcode"] = Variant::mkInt(-(int)ec);
         docObj.parseError->props["reason"] = Variant::mkStr(XML_ErrorString(ec));
-        docObj.parseError->props["line"] = Variant::mkLong((long long)XML_GetCurrentLineNumber64(p));
-        docObj.parseError->props["linepos"] = Variant::mkLong((long long)XML_GetCurrentColumnNumber64(p));
-        docObj.parseError->props["column"] = Variant::mkLong((long long)XML_GetCurrentColumnNumber64(p));
+        docObj.parseError->props["line"] = Variant::mkLong((long long)XML_GetCurrentLineNumber(p));
+        docObj.parseError->props["linepos"] = Variant::mkLong((long long)XML_GetCurrentColumnNumber(p));
+        docObj.parseError->props["column"] = Variant::mkLong((long long)XML_GetCurrentColumnNumber(p));
         XML_ParserFree(p);
         docObj.doc = ctx.doc;
         return false;

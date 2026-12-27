#!/usr/bin/env python3
import os, sys

print("Content-Type: text/plain\r\n\r\n", end="")
print("Method:", os.environ.get("REQUEST_METHOD"))
print("Query:", os.environ.get("QUERY_STRING"))
if os.environ.get("REQUEST_METHOD") == "POST":
    print("Body:", sys.stdin.read())
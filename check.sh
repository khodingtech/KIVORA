set -eu
python3 build.py
gcc -std=gnu11 -O2 -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections test.c -lcrypto -o out/test
out/test
python3 verify.py
gcc -std=gnu11 -O2 -Wno-deprecated-declarations -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections licence_tests.c -lcrypto -o out/licence_tests
out/licence_tests

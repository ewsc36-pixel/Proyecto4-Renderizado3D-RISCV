#!/bin/sh
set -eu
cc -std=c11 -O2 -Wall -Wextra -Imain main/renderer_display.c main/test_display.c host_tests/test_display_host.c -o /tmp/p4_display_test
/tmp/p4_display_test

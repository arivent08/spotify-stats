# Makefile
# Spotify Stats
# Author: Felix
#
# Defines build instructions and dependencies for compiling
# the Spotify Stats application.

spotify: src/main.c src/utils.c src/streams.c src/stats.c src/output.c src/hash_table.c src/filter.c src/exclusions.c src/cli.c lib/cJSON.c src/utils.h src/streams.h src/stats.h src/output.h src/hash_table.h src/filter.h src/exclusions.h src/cli.h lib/cJSON.h
	gcc -std=c17 -Wall -Wextra -g -Ilib src/main.c src/utils.c src/streams.c src/stats.c src/output.c src/hash_table.c src/filter.c src/exclusions.c src/cli.c lib/cJSON.c -o spotify
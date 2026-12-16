# Makefile
# Spotify Stats
# Author: Felix
#
# Defines build instructions and dependencies for compiling
# the Spotify Stats application.

spotify: src/main.c src/streams.c src/stats.c src/hash_table.c lib/cJSON.c src/streams.h src/stats.h src/hash_table.h lib/cJSON.h
	gcc -std=c17 -Wall -Wextra -g -Ilib src/main.c src/streams.c src/stats.c src/hash_table.c lib/cJSON.c -o spotify
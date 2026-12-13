spotify: src/main.c src/streams.c lib/cJSON.c
	gcc -Wall -Wextra -g -Ilib src/main.c src/streams.c lib/cJSON.c -o spotify
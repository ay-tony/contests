CC=clang++
CFLAGS=-std=c++2c -Weverything -I./includes -Wno-safe-buffer-usage-suggestions -Wno-c++98-compat -Wno-c++98-compat-pedantic -Wno-old-style-cast -Wno-sign-conversion -Wno-sign-compare -fsanitize=undefined,address -O3 -ffast-math -march=native -g

%: %.cpp %.in
	touch $@.in
	$(CC) $@.cpp -o $@ $(CFLAGS)
	$@ < $@.in
	$@ < $@.in > $@.out


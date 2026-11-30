# STANDARD

target/mvsh: main.c
	mkdir -p target
	gcc main.c -o target/mvsh

# DEBUG

debug: target/debug/mvsh

target/debug/mvsh: main.c
	mkdir -p target/debug
	gcc -g main.c -o target/debug/mvsh

# CLEAN

clean:
	rm -rf target
prog=deq

# 1. Compile deq.c into an object file with Position Independent Code (PIC)
deq.o: deq.c deq.h error.h
	gcc -c -fPIC -o deq.o deq.c

# 2. Turn that object file into a shared library (.so)
libdeq.so: deq.o
	gcc -shared -o libdeq.so deq.o

# 3. Compile main.c and link it against your new library to create 'try'
try: main.c libdeq.so
	gcc -o try main.c -L. -ldeq -Wl,-rpath=.

# Clean up files
clean:
	rm -f deq.o libdeq.so try
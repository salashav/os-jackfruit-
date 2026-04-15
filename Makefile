obj-m += monitor.o

all:
	gcc -O2 -Wall engine.c -o engine
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean
	rm -f engine containers.txt *.log
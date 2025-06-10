obj-m += lab5_1.o
obj-m += lab5_2.o

KDIR = /lib/modules/$(shell uname -r)/build

all:
	make -C $(KDIR) M=$(PWD) modules
	gcc -o user user.c

clean:
	make -C $(KDIR) M=$(PWD) clean
	rm -f lab_user
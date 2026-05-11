CC=gcc  #compiler
 
all: dh_assign_1 rsa_assign_1

dh_assign_1: dh_assign_1.c
	gcc dh_assign_1.c -o dh_assign_1 -lgmp
	
rsa_assign_1: rsa_assign_1.c
	gcc rsa_assign_1.c -o rsa_assign_1 -lgmp
	
clean:
	rm -f *.o dh_assign_1 rsa_assign_1

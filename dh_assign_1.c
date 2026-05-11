#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <gmp.h>

/*Base can either be 10 or 16*/
#define BASE 10

int isnumber(char* string);

int main(int argc, char **argv) {

	int opt;
	char* outputPath;
	char* prime;
	char* primitive_root;
	char* key_A;
	char* key_B;

	int outputFlag = 0;
	int primeFlag = 0;
	int rootFlag = 0;
	int keyAFlag = 0;
	int keyBFlag = 0;

	while( (opt = getopt(argc, argv, "o:p:g:a:b:h")) != -1 ){
   		switch(opt){
   			case 'o':
   				outputPath = optarg;
   				outputFlag = 1;
   				break;
   			case 'p':
   				if(isnumber(optarg)){
   					prime = optarg;
   					primeFlag = 1;
   				}else{
   					printf("The -p flag must be a number.\n"); 
   					return -1;
   				}
   				break;
   			case 'g':
   				if(isnumber(optarg)){
   					primitive_root = optarg;
   					rootFlag = 1;
   				}else{
   					printf("The -g flag must be a number.\n"); 
   					return -1;
   				}
   				break;
   			case 'a':
   			   	if(isnumber(optarg)){
   					key_A = optarg;
   					keyAFlag = 1;
   				}else{
   					printf("The -a flag must be a number.\n"); 
   					return -1;
   				}
   				break;
   			case 'b':
   			   	if(isnumber(optarg)){
   					key_B = optarg;
   					keyBFlag = 1;
   				}else{
   					printf("The -b flag must be a number.\n"); 
   					return -1;
   				}
   				break;
   			case 'h':
   				printf("Options:\n");
   				printf("-o	path	Path to output file\n");
   				printf("-p	number	Prime number\n");
   				printf("-g	number	Primitive Root for previous prime number\n");
   				printf("-a	number	Private key A\n");
   				printf("-b	number	Private key B\n");
   				printf("-h		This help message\n");
   				return 0;
   			case '?':
   				printf("Unknown option use -h for help.\n");
   				return -1;
		}
	}

	/*Checking that all the required flags are set.*/
	if( !(outputFlag && primeFlag && rootFlag && keyAFlag && keyBFlag) ){
		printf("Some of the required flags are missing use -h for help.\n");
		return -1;
	}

	mpz_t privkey_a;
	mpz_t privkey_b;
	mpz_t p;
	mpz_t g;

	mpz_t pubkey_a;
	mpz_t pubkey_b;
	mpz_t shared_keyA;
	mpz_t shared_keyB;

	mpz_init_set_str(privkey_a, key_A, BASE);
	mpz_init_set_str(privkey_b, key_B, BASE);
	mpz_init_set_str(p, prime, BASE);
	mpz_init_set_str(g, primitive_root, BASE);

	mpz_init(pubkey_a);
	mpz_init(pubkey_b);
	mpz_init(shared_keyA);
	mpz_init(shared_keyB);

	mpz_powm(pubkey_a, g, privkey_a, p);
	mpz_powm(pubkey_b, g, privkey_b, p);

	mpz_powm(shared_keyA, pubkey_b, privkey_a, p);
	mpz_powm(shared_keyB, pubkey_a, privkey_b, p);

	/*Priting to verify that the calculations are indeed correct(Base 10).*/
	/*
   	printf("Output Path: %s\n", outputPath);
   	gmp_printf("Prime: %Zd\n", p);
   	gmp_printf("Primitive_root: %Zd\n", g);
  	gmp_printf("Private Key A: %Zd\n", privkey_a);
   	gmp_printf("Private Key B: %Zd\n", privkey_b);

   	gmp_printf("Public Key A: %Zd\n", pubkey_a);
   	gmp_printf("Public Key B: %Zd\n", pubkey_b);

   	gmp_printf("Shared Secret Key(given to Alice by Bob): %Zd\n", shared_keyA);
   	gmp_printf("Shared Secret Key(given to Bob by Alice): %Zd\n", shared_keyB);
   	*/

	/*Printing to verify that the calculations are indeed correct(Base 16).*/
	/*
   	printf("Output Path: %s\n", outputPath);
   	gmp_printf("Prime: %#Zxd\n", p);
   	gmp_printf("Primitive_root: %#Zxd\n", g);
  	gmp_printf("Private Key A: %#Zx\n", privkey_a);
   	gmp_printf("Private Key B: %#Zx\n", privkey_b);

   	gmp_printf("Public Key A: %#Zx\n", pubkey_a);
   	gmp_printf("Public Key B: %#Zx\n", pubkey_b);

   	gmp_printf("Shared Secret Key(given to Alice by Bob): %#Zx\n", shared_keyA);
   	gmp_printf("Shared Secret Key(given to Bob by Alice): %#Zx\n", shared_keyB);
   	*/

	/*Clearing unused vars.*/
	mpz_clears(privkey_a, privkey_b, p, g, NULL);

	/*Checks if the shared key is the same for both parties*/
	if(mpz_cmp(shared_keyA,shared_keyB)){
		printf("Error in sharing the secret message.\n");
		return -1;
	}

	/*Appends the output to the desired file according to the chosen base.*/
	FILE* fp = fopen(outputPath, "w");

	if( fp == NULL){
		fprintf(stderr, "Error while opening the output file.");
		return -1;
	}else{
		if(BASE == 10){
			gmp_fprintf(fp, "%Zd, %Zd, %Zd\n", pubkey_a, pubkey_b, shared_keyA);
		}
		if(BASE == 16){
			gmp_fprintf(fp, "%#Zx, %#Zx, %#Zx\n", pubkey_a, pubkey_b, shared_keyA);
		}
	}

	fclose(fp);

	/*Clearing unused vars.*/
	mpz_clears(pubkey_a, pubkey_b, shared_keyA, shared_keyB, NULL);

   return 1;
}

/*Checks if the given string is a number(Either base 10 or base 16)*/
int isnumber(char* string){
	int l = strlen(string);
	for(int i = 0; i<l; i++){
		if(!isdigit(string[i]) && (BASE == 10)){
			return 0;
		}
		if(!isxdigit(string[i]) && (BASE == 16)){
			return 0;
		}
	}
	return 1;
}
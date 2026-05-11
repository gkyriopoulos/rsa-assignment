#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <gmp.h>
#include <time.h>

#define PUBLIC_KEY_FILE "public.key"
#define PRIVATE_KEY_FILE "private.key"

#define BASE 10
#define N 128

int key_generation(char* pubkey_file, char* privkey_file);
int encrypt(char* pubkey_file, char* input_file, char* output_file);
int decrypt(char* privkey_file, char* input_file, char* output_file);

int main(int argc, char **argv) {

	int opt;
	char* inputPath;
	char* outputPath;
	char* keyPath;

	int inputFlag = 0;
	int outputFlag = 0;
	int keyFlag = 0;
	int genFlag = 0;
	int deFlag = 0;
	int enFlag = 0;
	int req1 = 0;
	int req2 = 0;
	int req3 = 0;
	int req4 = 0;
	int genOK = 0;
	int deOK = 0;
	int enOK = 0;
	int genDONE = 0;
	int enDONE = 0;
	int deDONE = 0;

	while( (opt = getopt(argc, argv, "i:o:k:gdeh")) != -1 ){
   		switch(opt){
   			case 'i':
   				inputPath = optarg;
   				inputFlag = 1;
   				break;
   			case 'o':
   				outputPath = optarg;
   				outputFlag =1;
   				break;
   			case 'k':
   				keyPath = optarg;
   				keyFlag = 1;
   				break;
   			case 'g':
   				genFlag = 1;
   				break;
   			case 'd':
   				deFlag = 1;
   				break;
   			case 'e':
   				enFlag = 1;
   				break;
   			case 'h':
   				printf("Options:\n");
   				printf("-i	path	Path to the input file\n");
   				printf("-o	path	Path to the output file\n");
   				printf("-k	path	Path to the key file\n");
   				printf("-g		Perform RSA key-pair generation\n");
   				printf("-d		Decrypt input and store results to output\n");
   				printf("-e		Encrypt input and store results to output\n");
   				printf("-h	help	This help message\n");
   				return 0;
   			case '?':
   				fprintf(stderr, "Unknown option use -h for help.\n");
   				return -1;
		}	
	}
	
	/*Flag requirements for each function*/
	if(!genFlag && !deFlag && !enFlag){
		fprintf(stderr, "One of the arguements -g, -d, -e must be used.\n");
		return -1;
	}else{
		req1 = 1;
	}
	
	if(genFlag && (outputFlag || inputFlag || keyFlag || deFlag || enFlag)){
		fprintf(stderr, "The arguements -o, -i, -k, -e, -d cant be used with -g.\n");
		return -1;
	}else{
		req2= 1;
	}

	if( (deFlag || enFlag) && !(outputFlag && inputFlag && keyFlag) ){
		fprintf(stderr, "The arguements -i,-o and -k are always required when using -e/-d.\n");
		return -1;
	}else{
		req3 = 1;
	}

	if( deFlag && enFlag ){
		fprintf(stderr, "You can't encrypt and decrypt at the same time.\n");
		return -1;
	}else{
		req4 = 1;
	}

	/*Checking that the requirements are ok for each function.*/
	if( req1 && req2 && genFlag ){
		genOK = 1;
	}else if( req1 && req3 & req4 & deFlag ){
		deOK = 1;
	}else if ( req1 && req3 & req4 & enFlag ){
		enOK = 1;
	}else{
		fprintf(stderr, "Incorrect argument formatting use -h for help.\n");
		return -1;
	}

	/*If all the generation arguements are ok execute.*/
	if(genOK){
		genDONE = key_generation(PUBLIC_KEY_FILE, PRIVATE_KEY_FILE);
		printf("Key generation done!\n");
		if( genDONE != 1 ){
			fprintf(stderr, "Error in the key generation process.\n");
			return -1;
		}
	}

	/*If all the encryption arguements are ok execute.*/
	if(enOK){
		enDONE = encrypt(keyPath, inputPath, outputPath);
		printf("Encryption done!\n");
		if( enDONE != 1 ){
			fprintf(stderr, "Error in the encryption proccess.\n");
			return -1;
		}
	}

	/*If all the decryption arguements are ok execute.*/
	if(deOK){
		deDONE = decrypt(keyPath, inputPath, outputPath);
		printf("Decryption done!\n");
		if( deDONE != 1 ){
			fprintf(stderr, "Error in the decryption process.\n");
			return -1;
		}
	}

	return 0;
}

int encrypt(char* pubkey_file, char* input_file, char* output_file){
	
	mpz_t e;
	mpz_t n;
	mpz_t encrypted_char;
	mpz_t char_to_encrypt;
	char* message = NULL;
	long int message_size;

	mpz_init(e);
	mpz_init(n);
	mpz_init(encrypted_char);
	mpz_init(char_to_encrypt);

	FILE* fp = fopen(pubkey_file, "r");

	/*Getting the e and n parameters from the public key file.*/
	if( fp == NULL ){
		fprintf(stderr, "Error while opening the public key file.\n");
		return -1;
	}else {
		mpz_inp_str(e, fp, BASE);
		mpz_inp_str(n, fp, BASE);
	}

	fclose(fp);

	/*Opening the input file.*/
	fp = fopen(input_file, "r");

	if( fp == NULL){
		fprintf(stderr, "Error while opening the input file.\n");
		return -1;
	}else{
		/*Going to the end of the file.*/
		fseek(fp, 0L, SEEK_END);
		/*Getting the file size.*/
		message_size = ftell(fp);
		/*Going back to the start of the file.*/
		fseek(fp, 0L, SEEK_SET);
		/*Dynamicly creating a buffer of the appropriate size.*/
		message = malloc(sizeof(char)*(message_size + 1));
		if(message == NULL){
			fprintf(stderr, "Error while allocating memory.\n");
			return -1; 
		}
		fread(message, sizeof(char), message_size, fp);
	}

	fclose(fp);

	/*Opening the output file.*/
	fp = fopen(output_file, "w");

	if( fp == NULL ){
		fprintf(stderr, "Error while opening the input file.\n");
		return -1;
	}else{
		/*Encrypting each character and writing it to the output file.*/
		for(int i=0; i<strlen(message); i++){
			char ch = message[i];
			mpz_set_ui(char_to_encrypt, ch);
			mpz_powm(encrypted_char, char_to_encrypt, e, n);
			gmp_fprintf(fp, "%Zd ", encrypted_char);
		}
	}

	/*Cleaning stuff.*/
	fclose(fp);
	free(message);
	mpz_clears(e, n, encrypted_char, char_to_encrypt, NULL);

	return 1;
}

int decrypt(char* privkey_file, char* input_file, char* output_file){
	
	mpz_t d;
	mpz_t n;
	mpz_t decrypted_char;
	mpz_t char_to_decrypt;
	char d_char;

	mpz_init(d);
	mpz_init(n);
	mpz_init(decrypted_char);
	mpz_init(char_to_decrypt);

	FILE* fp = fopen(privkey_file, "r");

	/*Getting the d and n parameters from the public key file.*/
	if( fp == NULL ){
		fprintf(stderr, "Error while opening the public key file.\n");
		return -1;
	}else {
		mpz_inp_str(d, fp, BASE);
		mpz_inp_str(n, fp, BASE);
	}

	fclose(fp);

	fp = fopen(input_file, "r");
	FILE* dfp = fopen(output_file, "w");

	if( fp == NULL ){
		fprintf(stderr, "Error while opening the input file.\n");
		free(dfp);
		return -1;
	}else if ( dfp == NULL ){
		fprintf(stderr, "Error while opening the output file.\n");
		free(fp);
		return -1;
	}else{
		/*Decrypting and simultaniously writting each character to the output file.*/
		while(mpz_inp_str(char_to_decrypt, fp, BASE) != 0){
			mpz_powm(decrypted_char, char_to_decrypt, d, n);
			d_char = mpz_get_ui(decrypted_char);
			fprintf(dfp,"%c", d_char);
		}
	}

	/*Cleaning stuff.*/
	fclose(fp);
	fclose(dfp);
	mpz_clears(d, n, decrypted_char, char_to_decrypt, NULL);

	return 1;
}

int key_generation(char* pubkey_file, char* privkey_file){

	/*Variable declaration and initialization.*/
	mpz_t p;
	mpz_t q;
	mpz_t n;
	mpz_t e;
	mpz_t d;
	mpz_t lambda;
	mpz_t gcd;

	/*UNCOMMENT HERE
	These are extra varriables required for the random p and q generation.
	gmp_randstate_t state;
	mpz_t seed;
	*/

	mpz_init(p);
	mpz_init(q);
	mpz_init(n);
	mpz_init(e);
	mpz_init(d);
	mpz_init(lambda);
	mpz_init(gcd);

	/*UNCOMMENT HERE
	 Automatic p,q generation
	 This code segments randomly generates LARGE ps and qs

	//Calculating the seed according to the current time.
	mpz_init_set_ui(seed, time(NULL));
	gmp_randinit_default(state);

	//Getting the state varriable.
	gmp_randseed(state, seed);

	//Generating the random numbers(uniformly distributed).
	mpz_urandomb(p,state,N);
	mpz_urandomb(q,state,N);

	//Getting the next prime closest to the randomly generated numbers.
	mpz_nextprime(p,p);
	mpz_nextprime(q,q);
	*/

	/*Non automatic p,q selection, it doesnt work for large p and qs
	(comment from here to END to deactivate*/
	gmp_printf("Enter the first number: ");
	gmp_scanf("%Zd", p);
	gmp_printf("Enter the second number: ");
	gmp_scanf("%Zd", q);

	if( mpz_probab_prime_p(p, 50) != 2 ){
		gmp_fprintf(stderr, "The first number is probably not a prime.\n");
		return -1;
	}

	if( mpz_probab_prime_p(q, 50) != 2 ){
		gmp_fprintf(stderr, "The first second is probably not a prime.\n");
		return -1;
	}
	//END

	/*Calculating n.*/
	mpz_mul(n,p,q);

	mpz_sub_ui(p,p,1);
	mpz_sub_ui(q,q,1);

	/*Calculating lambda.*/
	mpz_mul(lambda,p,q);

	/*Checking the e requirements.*/
	while(1){
		mpz_gcd(gcd,e,lambda);
		if( (mpz_cmp_ui(gcd,1) == 0) && (mpz_cmp_ui(e,1) > 0) && (mpz_cmp(e,lambda) < 0) ){
			break;
		}
		mpz_add_ui(e,e,1);
	}

	/*Calculating d.*/
	mpz_invert(d, e, lambda);

	/*Creating and writing to the key file.*/
	FILE *pubkf = fopen(PUBLIC_KEY_FILE, "w");
	FILE *privkf = fopen(PRIVATE_KEY_FILE, "w");

	/*Writting to the public key file.*/
	if( pubkf == NULL ){
		fprintf(stderr, "Error while opening the public key file.\n");
		free(privkf);
		return -1;
	}else if( gmp_fprintf(pubkf, "%Zd %Zd", e, n) == -1 ){
		fprintf(stderr, "Error while writing to the public key file.\n");
		free(pubkf);
		free(privkf);
		return -1;
	}

	/*Writting to the private key file.*/
	if ( privkf == NULL ){
		fprintf(stderr, "Error while opening the private key file.\n");
		free(pubkf);
		return -1;
	}else if( gmp_fprintf(privkf, "%Zd %Zd", d, n) == -1 ){
		fprintf(stderr, "Error while writing to the private key file.\n");
		free(pubkf);
		free(privkf);
		return -1;
	}

	/*Cleaning stuff.*/
	fclose(pubkf);
	fclose(privkf);
	mpz_clears(p,q,n,e,d,lambda,gcd,NULL);

	/*UNCOMMENT HERE
	Extra clearing for the auto generation
	mpz_clear(seed);
	gmp_randclear(state); 
	*/

	return 1;
}
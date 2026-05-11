 ####################################### README.txt ########################################################
 # gcc (GCC) 12.2.0                                                                                        #
 # --------------------------------------------------------------------------------------------------------#
 # After downloading the zip file and changing to the working directory, use the command 'make' to compile #
 # both programs. Also, in order to clean the object files use the command 'make clean'.                   #
 # --------------------------------------------------------------------------------------------------------#
 # Diffie-Hellman Key Exchange:                                                                            #                                                         
 # Implemented as described. All of the flags should be used. Use -h for help. The tool also works in hex  #
 # if the BASE is changed inside the .c file.                                                              #
 # The input should be in this form:                                                                       #
 #                                                                                                         #
 # ./dh_assign_1 -o <output> -p <prime> -g <base> -a <secret_number_1> -b <secret_number_2>                #
 # --------------------------------------------------------------------------------------------------------#
 # RSA:                                                                                                    #
 # Implemented as described. The -g, -e and -d functions have to be performed seperatelly. For example you # 
 # cant use the -g and the -e flags at the same time. Use -h for help.                                     #
 # The input should be in this form:                                                                       #
 #                                                                                                         #
 # ./rsa_assign_1 -g                                                                                       #
 # ./rsa_assign_1 -i <input> -o <output> -k public.key -e                                                  #
 # ./rsa_assign_1 -i <input> -o <output> -k private.key -d                                                 #
 #                                                                                                         #
 # I only encountered one problem  during the implementation. In order to check if the numbers that the    #
 # user gives through the commandline (p and q) are actually prime you have to use the function            #
 # mpz_probab_prime_p(const mpz_t n, int reps) of the gmp library. This function identifies a composite    #
 # number as prime with an asymptotic probability of less than 4^(-reps). Meaning that everything works    #
 # fine with relativelly small primes (about 10-15 digits). But, if bigger primes are used this function   #
 # cant identify them for sure. This is critical because in the RSA paper it says that the primes          #
 # have to be large, thus ensuring that the encryption function is an one-way trapdor function.            #
 # One solution to the problem that I thought of is to generate one large random number each time          #
 # the program executes and then using the function mpz_nextprime to get the closest prime to this         #
 # random number. This skips the "prime test" problem that I mentioned above. I implemented                #
 # both ways. The random generation solution is in comment brackets inside the rsa_assign_1.c file.        #
 # I didn't implement it seperatelly because I wanted to follow as it was described the structure of the   #
 # assigment.                                                                                              #
 ###########################################################################################################

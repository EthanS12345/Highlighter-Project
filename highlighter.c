#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <stdbool.h>

/*
This is the implementation of the highlighter program.
Please read the documentation in the README before you start working on this file.
*/

// Color codes to use in your program. Print a color first, then your text, then the reset color.
static const char* COLOR_RED = "\033[0;31m";
static const char* COLOR_GREEN = "\033[0;32m";
static const char* COLOR_BLUE = "\033[0;34m";
static const char* COLOR_YELLOW = "\033[1;33m";
static const char* COLOR_MAGENTA = "\033[0;35m";
static const char* COLOR_CYAN = "\033[0;36m";
static const char* COLOR_WHITE = "\033[1;37m";
static const char* COLOR_RESET_COLOR = "\033[0m";


// These function prototypes / definitions are suggestions but not required to implement.
// typedef struct Settings with fields FILE*/handle input_stream, output_stream; strings search_text, prefix, postfix; and boolean no_color;
// void print_help()
// void print_error(const char* error_message)
// void output_final_result(int count, const char* search_text)
// const char* get_color_code(const char* color_str)
// int process_args(int argc, char* argv[], Settings* settings)
// int parse_line(Settings* settings, char* line)
// ...

typedef struct{//Struct that keeps track of all values for the specific CLI input
	char* input_path;
	char* output_path;
	FILE* input;//Input file
	FILE* output;//Output File
	char* text;//Text to be highlighted
	const char* color;//Color to be used
	char* prefix;
	char* postfix;
	bool no_color;//If there should be a color or not
}Options_t;

void init_fields(Options_t *fields){//Function that initializes the defaults
	fields -> input_path = NULL;
	fields -> output_path = NULL;
	fields -> input = stdin;
	fields -> output = stdout;
	fields -> text = NULL;
	fields -> color = COLOR_RED;	
	fields -> prefix = "";
	fields -> postfix = "";
	fields -> no_color = false;
}	

void parse(int argc, char* argv[], Options_t* fields){//Function that parses the input and gives values to each variable in the struct
	for (int i = 1; i < argc; i++){//Iteratres through every argument in the CLI each index of the array is a new character/argument separated by whitespace
                //printf("Passed in text is %s\n", argv[i]);
                if(strncmp(argv[i], "-h", 7) == 0 || strncmp(argv[i], "--help", 7) == 0){//Checks for the help flag and if so prints out the help menu and exits
                        printf("Help Menu");
                        exit(0);
                }
                else if (strncmp(argv[i], "-i", 8) == 0 || strncmp(argv[i], "--input", 8) == 0){//Checks for the input flag
                        //printf("Input Flag was Found\n");
			//printf("%d is i\n", i);
			if (++i >= argc) {//Checks if the input flag exists by checking if the file name after the flag is within the argument count
                                fprintf(stderr, "Error: Missing input filename.\n");//If not prints out and error and exits
                                exit(1);
                                }
			//printf("%d is i\n", i);
                        fields -> input_path = argv[i];//Otherise sets input to the file opened in read mode
			/*if (!fields->input) {//Checks if the field was opened properly and if not prints out an error and exits
       				fprintf(stderr, "Error: Could not open input file '%s'.\n", argv[i]);
        			exit(1);
    				}*/
                }
		else if (strncmp(argv[i], "-o", 9) == 0 || strncmp(argv[i], "--output", 9) == 0){//Same thing as input just opens in write mode
                        if (++i >= argc) {
				//printf("No Output File given\n");
                                fprintf(stderr, "Error: Missing output filename.\n");
                                exit(1);
                                }
                        fields -> output_path = argv[i];
                	/*if (!fields->output) {
                                fprintf(stderr, "Error: Could not open input file '%s'.\n", argv[i]);
                                exit(1);
                                } */      
		}
                else if(strncmp(argv[i], "-c", 8) == 0 || strncmp(argv[i], "--color", 8) == 0){//Checks for the color flag
                        if (++i >= argc) {//Same error checkign to see if the color is given
                                fprintf(stderr, "Error: Missing Color.\n");
                                exit(1);
                                }
			char* col = argv[i];//creates a character pointer to the argument after teh flag
            		//printf("Color is %s\n", col);
			if (strncmp(col, "RED", 10) == 0) fields->color = COLOR_RED;//Sets the color to whatever it matches to using the colors given
            		else if (strncmp(col, "GREEN", 10) == 0) fields->color = COLOR_GREEN;
            		else if (strncmp(col, "YELLOW", 10) == 0) fields->color = COLOR_YELLOW;
           		else if (strncmp(col, "BLUE", 10) == 0) fields->color = COLOR_BLUE;
            		else if (strncmp(col, "MAGENTA", 10) == 0) fields->color = COLOR_MAGENTA;
            		else if (strncmp(col, "CYAN", 10) == 0) fields->color = COLOR_CYAN;
			else {//If the color given does not match any of the established ones prints out an error and exits
                		fprintf(stderr, "Error: Invalid color '%s'\n", col);
                		exit(1);
            			}
                }
                else if(strncmp(argv[i], "--no-color", 8) == 0){//If the no color flag exists change no color to true
                        fields -> no_color = true;
                }
                else if(strncmp(argv[i], "--prefix", 9) == 0){//Checks for the prefix flag
                        if (++i >= argc) {//Same error checking as above
                                fprintf(stderr, "Error: Missing Prefix Name.\n");
                                exit(1);
                                }
                        fields -> prefix = argv[i];//Sets the prefix to whatever follows as long as the above error checking does not run
                }
                else if(strncmp(argv[i], "--postfix", 10) == 0){//Same code as the prefix just postfix
                        if (++i >= argc) {
                                fprintf(stderr, "Error: Missing Postfix Name.\n");
                                exit(1);
                                }
                        fields -> postfix = argv[i];
                }
                else{//After checkign all other flags the last remaining one should be the text that will be highlighted
                        //printf("Else is run with argument %s\n", argv[i]);
			if(fields->text != NULL){//If it is not null will print out an error
                                fprintf(stderr, "Error: Only one search argument allowed. \n");
                                exit(1);
                        }
			if(strnlen(argv[i], 5) == 0){
				//printf("Empty String Passed in\n");
				fprintf(stderr, "Error: Empty Text Invalid. \n");
                                exit(1);
			}
			//printf("Hello\n");
                        fields->text = argv[i];//Otherwise sets it to whatever the last argument is
                
			//printf("%s is the text \n", argv[i]);
			//printf("%s is the text \n", fields->text);
			}
	}//For loop
	if(fields->text == NULL){//Checks if it is NULL then prints out an error since the text is never given and exits
		fprintf(stderr, "Error: Missing Text. \n");
		exit(1);	
	}
	//exit(0);
}


void process_stream(Options_t* fields){
	char line[1024];//Character array that contains what fgets writes to and determines how many bytes the function will read out if it doesn't encoutner EOF or \n
	int total_matches = 0;//Variable that keeps track of every match found from the input string
	while(fgets(line, sizeof(line), fields->input) != NULL){//While loop that runs until fgets returns the NULL value meaning it reached the end of the file
		char* position = line;//Pointer that points to the first character in the line string
		while(*position != '\0'){//Lopp that continues checking the line until it reaches the null terminator that fgets adds to the array
		if (strncmp(position, fields->text, strlen(fields->text)) == 0){//Checks if starting at the first position then next x number of bytes is equivalent to the input text
		//The number of bytes compared is equivalent to the length of the string so if the length is 5 the first 5 bytes is compared to the input string
			if(fields -> no_color == false){//Checks if the word is meant to be highlighted
				fprintf(fields->output, "%s%s%s%s%s", //Using fprintf it prints to the output file given or default stdout the prefix, adds the color, the text, resets the color
						fields->prefix, fields->color, fields->text, COLOR_RESET_COLOR, fields->postfix);//And then the postifx
					//You must add COLOR_RESET_COLOR otherwise everything following color will be highlighted
			}
			else{
				fprintf(fields->output, "%s%s%s", 
						fields->prefix, fields->text, fields->postfix);//Uses similar logic as above but because no_color doesn't include the color or reset 
			}
			position += strlen(fields->text);//Iterates the position pointer by the length of the input string becasue you found a match and therfore can skip the length of the string
			total_matches += 1;//Adds 1 to the total matches variable as it found a match
		}
		else{
			fputc(*position, fields->output);//Using fputc to print one character to the output file since you only are moving one byte ahead in the string/line
			position += 1;//Iteratres position so that it will check the next byte/position in the read string 
			}
		}
	}
	fprintf(stderr, "Highlighted %d matches.\n", total_matches);//Uses fprintf to print out to stderr the number of matches found

}

int main(int argc, char* argv[] /* Options_t* fields*/) {
    Options_t fields;//Creates the struct
    init_fields(&fields);//Initalizes the structure's inital values
    parse(argc, argv, &fields);//Parses the CLI
    //printf("%s%s%s\n", COLOR_RED, fields.text, COLOR_RESET_COLOR);
    //printf("\033[0;31m%s\033[0m\n",fields.text); 
    //printf("%s%s%s\n", fields.color, fields.text, COLOR_RESET_COLOR);
    //printf("Parse ran fine\n");
    //printf("Output file is %s\n", fields.output_path);
    //fprintf(stdout, "Hello\n");
    if(fields.input_path != NULL){
	    fields.input = fopen(fields.input_path, "r");
	    if (!fields.input) {//Checks if the field was opened properly and if not prints out an error and exits
                                fprintf(stderr, "Error: Could not open input file '%s'.\n", fields.input_path);
                                exit(1);
    		}
    }
    /*else{
    	fields.input = fopen(stdin, "r");
    }*/
    //printf("Input Path was opened properly or not required\n");
    if(fields.output_path != NULL){
    	fields.output = fopen(fields.output_path, "w");
	if (!fields.output) {
                                fprintf(stderr, "Error: Could not open input file '%s'.\n", fields.output_path);
                                exit(1);
                                }
    }
    /*else{
    	fields.output = fopen(stdout, "w");
    }*/
    //printf("Output Path was opened properly or not required\n");
    process_stream(&fields); //Processes the input stream and highlights it
    //printf("Process Stream ran without error/exit\n");
    if(fields.input != stdin){//Checks if the input file was not stdin and if it was closes that file
    	fclose(fields.input);
    }
    //printf("Closing input file ran fine\n");
    if(fields.output != stdout){//Same check just for the output file and stdout
    	fclose(fields.output);
    }
    //printf("Closing output file ran fine\n");
    return 0;
}

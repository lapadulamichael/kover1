#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
// ---------

// The help to display
#define HELP "Usage: kover SUBCOMMAND\n\
Handles positioning of communication antennas by reading a scene on stdin.\n\
\n\
SUBCOMMAND is mandatory and must take one of the following values:\n\
  bounding-box: returns a bounding box of the loaded scene\n\
  describe: describes the loaded scene in details\n\
  help: shows this message\n\
  summarize: summarizes the loaded scene\n\
\n\
A scene is a text stream that must satisfy the following syntax:\n\
\n\
  1. The first line must be exactly 'begin scene'\n\
  2. The last line must be exactly 'end scene'\n\
  3. Any line between the first and last line must either be a building line\n\
     or an antenna line\n\
  4. A building line has the form 'building ID X Y W H' (with any number of\n\
     blank characters before or after), where\n\
       ID is the building identifier\n\
       X is the x-coordinate of the building\n\
       Y is the y-coordinate of the building\n\
       W is the half-width of the building\n\
       H is the half-height of the building\n\
  5. An antenna line has the form 'antenna ID X Y R' (with any number of\n\
     blank characters before or after), where\n\
       ID is the building identifier\n\
       X is the x-coordinate of the antenna\n\
       Y is the y-coordinate of the antenna\n\
       R is the radius scope of the antenna\n"

// The maximum length of a line in a scene stream
#define MAX_LENGTH 50
// The maximum length of an identifier
#define MAX_LENGTH_ID 10
// The maximum number of buildings in a scene
#define NUM_MAX_BUILDINGS 100
// The maximum number of antennas in a scene
#define NUM_MAX_ANTENNAS 100
// The maximum number of tokens in a line
#define MAX_NUM_TOKENS 6
// The maximum lenght of a token in a line
#define MAX_TOKEN_LENGTH 10

#define DELIMS " "

// Types
// -----

// A building
struct Building {
  // The identifier of the building
  char id[MAX_LENGTH_ID + 1];
  // The x coordinate of the building
  int x;
  // The y coordinate of the building
  int y;
  // The half width of the building (half length in x direction)
  int w;
  // The half height of the building (half length in y direction)
  int h;
};

// An antenna
struct Antenna {
  // The identifier of the antenna
  char id[MAX_LENGTH_ID + 1];
  // The x coordinate of the antenna
  int x;
  // The y coordinate of the antenna
  int y;
  // The radius of the antenna
  int r;
};

// A scene
struct Scene {
  // The number of building in the scene
  unsigned int num_buildings;
 // The buildings of the scene
  struct Building buildings[NUM_MAX_BUILDINGS];
  // The number of antennas in the scene
  unsigned int num_antennas;
  // The antennas of the scene
  struct Antenna antennas[NUM_MAX_ANTENNAS];
};

// A parsed line
struct ParsedLine {
  // The number of parsed token
  unsigned int num_tokens;
  // The tokens
  char tokens[MAX_NUM_TOKENS][MAX_TOKEN_LENGTH];
  // The number of the line
  int line_number;
};

//Global variables
struct Scene scene;
int sort_type;

//Functions

/**
 * Checks if the given subcommand is valid
 *
 * @param subcom  The given subcommand
 */
int check_arg_valide(const char* subcom){
	if (strcmp(subcom, "bounding-box") != 0 &&
      		strcmp(subcom, "describe") != 0 &&
      		strcmp(subcom, "help") != 0 &&
	      	strcmp(subcom, "summarize") != 0) {
		return 0;
	}    
	return 1;
}

/**
 * Returns the content of a specific line
 *
 * @param file	The stdin with all the lines
 * @param ligne	The specific wanted line
 */
char* get_line(FILE* file, int ligne) {
	static char line[MAX_LENGTH];
    	int current_line = 0;
    	rewind(file);
   	while (fgets(line, sizeof(line), file) != NULL) {
        	current_line++;
        	if (current_line == ligne) {
            		line[strcspn(line, "\n")] = '\0';
            		return line;
        	}
    	}
    	return NULL;
}

/**
 * Returns the total amount of lines in the stdin
 *
 * @param file Contains the stdin
 */
int get_number_of_lines(FILE* file) {
	static char line[MAX_LENGTH];
	int current_line = 1;

	while (fgets(line, sizeof(line), file) != NULL) {
		current_line++;
	}
	rewind(file);
	return current_line;
}

/**
 * Verifies the first line is valid
 */
int verif_first(){
  	char *line = get_line(stdin, 1);
  	if (line == NULL || strcmp(line, "begin scene") != 0){
          	fprintf(stderr, "error: first line must be exactly 'begin scene'\n");
          	return 0;
  	}
  	return 1;
}

/**
 * Verifies the last line is valid
 */
int verif_last(){
	int count = get_number_of_lines(stdin);
	//get the number of the last line
  	char *line = get_line(stdin, count);
  	if (line == NULL || strcmp(line, "end scene") != 0){
          	fprintf(stderr, "error: last line must be exactly 'end scene'\n");
          	return 0;
  	}
  	return 1;  
}

/**
 * Parses a given line into tokens using a delimiter ," " in this case, to then assign 
 * them to a ParsedLine struct.
 *
 * @param line		The given line to parse
 * @param line_number	The number of the line in the stdin
 * @param parsed_line	The ParsedLine struct to assign the tokens to
 */
int parse_line(const char *line, int line_number, struct ParsedLine *parsed_line) {
  	char temp_line[MAX_LENGTH];
	//copy line to avoid modifying it
  	strcpy(temp_line, line);

  	parsed_line->num_tokens = 0;
  	parsed_line->line_number = line_number;

  	char *token = strtok(temp_line, DELIMS);
  	while (token != NULL) {
		strncpy(parsed_line->tokens[parsed_line->num_tokens], token, MAX_TOKEN_LENGTH - 1);
		parsed_line->num_tokens++;
		//seperate the string into tokens using the delimiter
		token = strtok(NULL, DELIMS);
  	}
}

/**
 * Verify that the given id is valid. If it isn't, print an error message using the line number
 *
 * @param id		The given id to verify
 * @param line_number	The number of the line that is being verified
 */
int verif_id(char* id, int line_number) {
	char* temp = id;
	//iterate through each char of the string
	while (*id) {
		//id has to be letters and numbers
		if (!isalpha(*id) && !isdigit(*id)) {
			fprintf(stderr, "error: invalid identifier \"%s\" (line #%d)\n", temp, line_number);
			return 0;
        	}
        	id++;
	}
	return 1;
}

/**
 * Verifies that the given argument is a positive int
 *
 * @param arg 	The argument
 */
int verif_posint(char* arg) {
	//cast char to int
	int temp = atoi(arg);
	if (temp < 0) {
		return 0;
	}
        return 1;
}

/**
 * Verifies that the given argument is a valid int
 *
 * @param arg	The argument
 */
int verif_int(char* arg) {
	//first digit cant be a 0 unless its a one digit int
	if (arg[0] == '0' && arg[1] != '\0') {
		return 0;
	}
	char* temp = arg;
	//iterate through each char of the string
        while (*arg) {
		//the char has to be a digit or a '-'
                if (!isdigit(*arg) && *arg != '-') {
                        return 0;
                }
        	arg++;
        }
	return 1;
}

/**
 * Verifies that x or y is valid. Has to be a valid integer. If not, print error message with the line number.
 *
 * @param xy		x or y of an antenna or a building
 * @param line_number	The number of the line
 */
int verif_x_y(char* xy, int line_number) {
	if (!verif_int(xy)){
		fprintf(stderr, "error: invalid integer \"%s\" (line #%d)\n", xy, line_number);
		return 0;
	}
	return 1;
}

/**
 * Verifies that w, h or r is valid. Has to be a positive integer. If not, print error message with the line number.
 *
 * @param whr		w, h or r of an antenna or building
 * @param line_number	The number of the line
 */
int verif_w_h_r(char* whr, int line_number) {
	if (verif_int(whr)) {
		if(verif_posint(whr)) {
			return 1;
		}
	}	
	fprintf(stderr, "error: invalid positive integer \"%s\" (line #%d)\n", whr, line_number);
	return 0;
}

/**
 * Adds the tokens of a parsed line to a building struct.
 *
 * @param newBuilding	The new building that is being created
 * @param parsed_line	The parsed line from where the tokens are taken to assign them to newBuilding
 */
void add_building_values(struct Building *newBuilding, struct ParsedLine parsed_line) {
        strncpy(newBuilding->id, parsed_line.tokens[1], MAX_LENGTH_ID -1);
        newBuilding->x = atoi(parsed_line.tokens[2]);
        newBuilding->y = atoi(parsed_line.tokens[3]);
        newBuilding->w = atoi(parsed_line.tokens[4]);
	newBuilding->h = atoi(parsed_line.tokens[5]);
}

/**
 * Create a new building struct. Verify that the tokens that will be added to it are valid before 
 * assigning them. Add the values and add the new building to the Scene array.
 *
 * @param parsed_line	The line struct from which the tokens will be taken from
 */
int build_building(struct ParsedLine parsed_line) {
	struct Building newBuilding;
	
	//verify the id is valid
	if(!verif_id(parsed_line.tokens[1], parsed_line.line_number)) {
		return 0;
	}
	//verify the x and y are valid
	if(!verif_x_y(parsed_line.tokens[2], parsed_line.line_number) ||
		       	!verif_x_y(parsed_line.tokens[3], parsed_line.line_number)) {
                return 0;
        }
	//verify the w and h are valid
	if(!verif_w_h_r(parsed_line.tokens[4], parsed_line.line_number) || 
			!verif_w_h_r(parsed_line.tokens[5], parsed_line.line_number)) {
                return 0;
        }
        add_building_values(&newBuilding, parsed_line);

	scene.num_buildings++;
	scene.buildings[scene.num_buildings - 1] = newBuilding;
	return 1;
}

/**
 * Adds the tokens of a parsed line to an antenna struct.
 *
 * @param newAntenna  	The new antenna that is being created
 * @param parsed_line   The parsed line from where the tokens are taken to assign them to newAntenna
 */
void add_antenna_values(struct Antenna *newAntenna, struct ParsedLine parsed_line) {
	strncpy(newAntenna->id, parsed_line.tokens[1], MAX_LENGTH_ID -1);
	newAntenna->x = atoi(parsed_line.tokens[2]);
	newAntenna->y = atoi(parsed_line.tokens[3]);
	newAntenna->r = atoi(parsed_line.tokens[4]);
}

/**
 * Create a new antenna struct. Verify that the tokens that will be added to it are valid before 
 * assigning them. Add the values and add the new building to the Scene array.
 *
 * @param parsed_line   The line struct from which the tokens will be taken from
 */
int build_antenna(struct ParsedLine parsed_line) {
	struct Antenna newAntenna;

        //verify the id is valid
	if(!verif_id(parsed_line.tokens[1], parsed_line.line_number)) {
		return 0;
	}
        //verify the x and y are valid
	if(!verif_x_y(parsed_line.tokens[2], parsed_line.line_number) ||
			!verif_x_y(parsed_line.tokens[3], parsed_line.line_number)) {
                return 0;
        }
	//verify the r is valid
	if(!verif_w_h_r(parsed_line.tokens[4], parsed_line.line_number)) {
                return 0;
        }
	add_antenna_values(&newAntenna, parsed_line);

	scene.num_antennas++;
	scene.antennas[scene.num_antennas -1] = newAntenna;
	return 1;
}

/**
 * Verify that a parsed line has the right amount of tokens. If not, print an error message with the 
 * line number. If the number is correct then build the correct struct (antenna or building).
 *
 * @param parsed_line	The parsed line
 * @param type		The type of the line, either a building or an antenna
 * @param token_num 	The correct number of tokens needed
 */
int verif_num_arg(struct ParsedLine parsed_line, char* type, int token_num) {
	if (parsed_line.num_tokens != token_num) {
		fprintf(stderr, "error: %s line has wrong number of arguments (line #%d)\n",
			       	type, parsed_line.line_number);
                        return 0;
	}
	if (type == "building") {
                if (!build_building(parsed_line)) {
                        return 0;
                }	
	}
	else if (type == "antenna") {
                if(!build_antenna(parsed_line)){
                        return 0;
                }
	}
	return 1;
}

/**
 * Assign the correct value to type and token_number depending on if it is an antenna or a building.
 * If it is not either, print a message with the line number.
 *
 * @param type_token	The token that is at the position of the type in the parsed line
 * @param type		The variable that needs to be modified to have the correct type
 * @param token_number	The variable that needs to be modified to have to correct token_number
 * @param line_number	The number of the line
 */
int classify_type(char *type_token, char **type, int *token_num, int line_number) {
	if (strcmp(type_token, "building") == 0) {
                  *type = "building";
                  *token_num = 6;
       	}else if (strcmp(type_token, "antenna") == 0) {
                  *type = "antenna";
                  *token_num = 5;
	}else {
                fprintf(stderr, "error: unrecognized line (line #%d)\n", line_number);
                return 0;
          }
	return 1;
}

/**
 * Parse all the lines in the stdin. Verify that the type and the number of tokens are valid.
 *
 * @param file	Contains the lines of the stdin
 */
int parse_all_lines(FILE *file) {
  	rewind(file);
  	int count = get_number_of_lines(file) - 1;
	//start at line 2 to avoid begin scene
  	int line_number = 2;
	
	//iterate through de file
  	while(line_number < count) {
	  	char *line = get_line(file, line_number);
	  	char *type;
	  	int token_num;
	  	struct ParsedLine parsed_line;
	  	parse_line(line, line_number, &parsed_line);
		
		//verify type (building or antenna)
	  	if (!classify_type(parsed_line.tokens[0], &type, &token_num, line_number)) {
		  	return 0;	
	  	}
		
		//verify number of arguments
	  	if (!verif_num_arg(parsed_line, type, token_num)) {
		  	return 0;
	  	}
	  	line_number++;
  	}
  	return 1;
}

/**
 * Returns the absolute value of a given value.
 *
 * @param value		The given value
 */
int abs(int value) {
	//returns absolute value of argument
	return (value < 0) ? -value : value;
}

/**
 * Checks if two buildings overlap horizontally and vertically.
 *
 * @param b1	A building
 * @param b2	Another building
 */
int overlaps(struct Building b1, struct Building b2) {
	//check if overlaps horizontally
	int overlapX = abs(b1.x - b2.x) < (b1.w + b2.w);
	//check if overlaps vertically
	int overlapY = abs(b1.y - b2.y) < (b1.h + b2.h);
	
	//if both and then overlaps
	return overlapX && overlapY;
}

/**
 * Iterates through all the buildings and compares each possible pair 
 * to check if they are unique or if they are overlapping.
 */
int verif_overlap_buildings() {
	//check every pair of building
	for (int i = 0; i < scene.num_buildings; i++) {
		for (int j = i + 1; j < scene.num_buildings; j++) {
			//check if pair has the same identifier
			if (strcmp(scene.buildings[i].id, scene.buildings[j].id) == 0) {
				fprintf(stderr, "error: building identifier %s is non unique\n", scene.buildings[j].id);
				return 0;
			}
			//check if pair overlaps
			if (overlaps(scene.buildings[i], scene.buildings[j])) {
				fprintf(stderr, "error: buildings %s and %s are overlapping\n", 
						scene.buildings[i].id, scene.buildings[j].id);
				return 0;
			}
		}
	}
	return 1;
}

/**
 * Iterates through each pair of antennas to check if two of them have to same position.
 */
int verif_posantenna() {
	//check every pair of antennas to see if they have the same position
        for (int i = 0; i < scene.num_antennas; i++) {
                for (int j = i + 1; j < scene.num_antennas; j++) {
                        if ((scene.antennas[i].x == scene.antennas[j].x)
				       	&& (scene.antennas[i].y == scene.antennas[j].y))  {
                                fprintf(stderr, "error: antennas %s and %s have the same position\n",
					       	scene.antennas[i].id, scene.antennas[j].id);
                                return 0;
                        }
		}
	}
	return 1;
}

/**
 * Runs all the functions to verify that the stdin is respects all the required criterias.
 *
 * @param file	The stdin
 */
int verification_in(FILE *file){
	//first line
	if (verif_first(file) == 0){
		return 0;
	}
	//last line
	if (verif_last(file) == 0){
		return 0;
       	}
	//parse all the stdin lines
	if (parse_all_lines(file) == 0) {
		return 0;
      	}
	//check the overlapping buildings	
	if (verif_overlap_buildings() == 0){
		return 0;
	}
	//check if some antennas have the same position
	if (verif_posantenna() == 0) {
		return 0;
	}
	return 1;
}

/**
 * Prints one of the 3 possible outcomes of no building.
 */
void no_buildings() {
	if (scene.num_antennas == 0) {
       		fprintf(stdout, "An empty scene\n");
	}
	else if (scene.num_antennas == 1) {
		fprintf(stdout, "A scene with 1 antenna\n");
	}
	else {
		fprintf(stdout, "A scene with %d antennas\n", scene.num_antennas);
	}
}

/**
 * Prints one of the 3 possible outcomes of one building.
 */
void one_building() {
	if (scene.num_antennas == 0) {
     		fprintf(stdout, "A scene with 1 building\n");
	}
	else if (scene.num_antennas == 1) {
		fprintf(stdout, "A scene with 1 building and 1 antenna\n");
	}
	else {
		fprintf(stdout, "A scene with 1 building and %d antennas\n", scene.num_antennas);
	}
}

/**
 * Prints one of the 3 possible outcomes of more than one building.
 */
void many_buildings() {
	if (scene.num_antennas == 0) {
		fprintf(stdout, "A scene with %d buildings\n", scene.num_buildings);
	}
        else if (scene.num_antennas == 1) {
  		fprintf(stdout, "A scene with %d buildings and 1 antenna", scene.num_buildings);
        }
        else {
		fprintf(stdout, "A scene with %d buildings and %d antennas\n",
                                        scene.num_buildings, scene.num_antennas);
	}
}

/**
 * Finds the correct one of the 9 possible stdouts of summarize() and prints it. 
 * Prints a summarized version of the scene.
 */
void summarize() {
	//handle the 9 possible casses 
	if (scene.num_buildings == 0) {
		no_buildings();
	}
	else if (scene.num_buildings == 1) {
		one_building();
	}
	else {
		many_buildings();
	}
}

/**
 * Compares antennas and buildings and sorts them by their id
 *
 * @param a	First element
 * @param b	Second element
 */
int sort_buildings_antennas(const void *a, const void *b) {
	if (sort_type == 0) {
		const struct Building *building_a = (const struct Building *)a;
    		const struct Building *building_b = (const struct Building *)b;
    		return strcmp(building_a->id, building_b->id);
	}
	else if (sort_type == 1) {
	        const struct Antenna *antenna_a = (const struct Antenna *)a;
       		const struct Antenna *antenna_b = (const struct Antenna *)b;
        	return strcmp(antenna_a->id, antenna_b->id);
	}
	return 1;
}

/**
 * Prints the elements of the scene sorted by their ids starting with the buildings and then the antennas.
 */
void describe() {
	sort_type = 0;
	qsort(scene.buildings, scene.num_buildings, sizeof(struct Building), sort_buildings_antennas);
	for (int i = 0; i < scene.num_buildings; i++) {
		fprintf(stdout, "  building %s at %d %d with dimensions %d %d\n", 
				scene.buildings[i].id, scene.buildings[i].x, 
				scene.buildings[i].y, scene.buildings[i].w, scene.buildings[i].h);
	}
	sort_type = 1;
	qsort(scene.antennas, scene.num_antennas, sizeof(struct Antenna), sort_buildings_antennas);
        for (int i = 0; i < scene.num_antennas; i++) {
                fprintf(stdout, "  antenna %s at %d %d with range %d\n",
                                scene.antennas[i].id, scene.antennas[i].x,
                                scene.antennas[i].y, scene.antennas[i].r);
        }
}

/**
 * Finds and returns the x coordinate that is the furthest to the left reached by any element of the scene. 
 */
int cote_ouest() {
	int min = scene.buildings[0].x - scene.buildings[0].w;
	for (int i = 1; i < scene.num_buildings; i++) {
		if ((scene.buildings[i].x - scene.buildings[i].w) < min) {
			min = scene.buildings[i].x - scene.buildings[i].w;
		}
	}
	for (int i = 0; i < scene.num_antennas; i++) {
                if ((scene.antennas[i].x - scene.antennas[i].r) < min) {
                        min = scene.antennas[i].x - scene.antennas[i].r;
                }
        }
	return min;
}

/**
 * Finds and returns the x coordinate that is the furthest to the right reached by any element of the scene.
 */
int cote_est() {
        int min = scene.buildings[0].x + scene.buildings[0].w;
        for (int i = 1; i < scene.num_buildings; i++) {
                if ((scene.buildings[i].x + scene.buildings[i].w) > min) {
                        min = scene.buildings[i].x + scene.buildings[i].w;
                }
        }
        for (int i = 0; i < scene.num_antennas; i++) {
                if ((scene.antennas[i].x + scene.antennas[i].r) > min) {
                        min = scene.antennas[i].x + scene.antennas[i].r;
                }
        }
        return min;
} 

/**
 * Finds and returns the y coordinate that is the furthest to the top reached by any element of the scene.
 */
int cote_nord() {
        int min = scene.buildings[0].y + scene.buildings[0].h;
        for (int i = 1; i < scene.num_buildings; i++) {
                if ((scene.buildings[i].y + scene.buildings[i].h) > min) {
                        min = scene.buildings[i].y + scene.buildings[i].h;
                }
        }
        for (int i = 0; i < scene.num_antennas; i++) {
                if ((scene.antennas[i].y + scene.antennas[i].r) > min) {
                        min = scene.antennas[i].y + scene.antennas[i].r;
                }
        }
        return min;
} 

/**
 * Finds and returns the y coordinate that is the furthest to the bottom reached by any element of the scene.
 */
int cote_sud() {
        int min = scene.buildings[0].y - scene.buildings[0].h;
        for (int i = 1; i < scene.num_buildings; i++) {
                if ((scene.buildings[i].y - scene.buildings[i].h) < min) {
                        min = scene.buildings[i].y - scene.buildings[i].h;
                }
        }
        for (int i = 0; i < scene.num_antennas; i++) {
                if ((scene.antennas[i].y - scene.antennas[i].r) < min) {
                        min = scene.antennas[i].y - scene.antennas[i].r;
                }
        }
        return min;
} 

/**
 * Prints the coordinates of the smallest possible rectangle that covers all the elements of the scene.
 */
void bounding_box() {
	if (scene.num_buildings == 0 && scene.num_antennas == 0) {
		fprintf(stdout, "undefined (empty scene)\n");
		return;
	}
	int gauche = cote_ouest();
	int droite = cote_est();
	int bas = cote_sud();
	int haut = cote_nord();
	
	fprintf(stdout, "bounding box [%d, %d] x [%d, %d]\n", gauche, droite, bas, haut);
}

/**
 * Executes the correct subcommand.
 *
 * @param subcom	The subcommand 
 */
int exec_subcommand(const char* subcom) {
	if (strcmp(subcom, "help") == 0) {
		printf("%s", HELP);
      	}
	else if(strcmp(subcom, "bounding-box") == 0) {
		bounding_box();
       	}
	else if(strcmp(subcom, "describe") == 0) {
		summarize();
		describe();
       	}
	else if(strcmp(subcom, "summarize") == 0) {
		summarize();
	}
}

//Main

/**
 * Main function
 *
 * @param argc  The number of arguments
 * @param argv  The arguments
 */
int main(int argc, char* argv[]) {
	//verify if there is a subcommand
	if (argc < 2) {
		fprintf(stderr, "error: subcommand is mandatory\n");
	  	return 1;
  	}
	//verify that the subcommand is valid
	if (!check_arg_valide(argv[1])){
       		fprintf(stderr, "error: subcommand '%s' is not recognized\n", argv[1]);
  	  	return 1;
 	}
	//skip this part if the subcommand is help 
  	if (strcmp(argv[1], "help") != 0) {
		//verify that everything in the stdin is correctly formated
		if (!verification_in(stdin)){
			return 1;
		}
  	}
	exec_subcommand(argv[1]);

  	return 0;
}

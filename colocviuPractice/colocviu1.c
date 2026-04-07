

/*
1. Search the entire subtree whose root is given as the first command-line argument for a file that satisfies all of the following conditions:
    - its name contains the substring given as the second command-line argument;
    - OPTIONAL: its permissions includes "r--" for owner;
    - OPTIONAL: its size is greater than 1024 bytes.
Consider only the first file that matches these criteria. If such a file is found, print its absolute path and size. Otherwise, display an appropriate message indicating that no such file was found.

2. If a file was found in step 1, then, starting from the offset given as the third command-line argument (represented as an unsigned short), read a 2-byte integer from the file.
 This number represents the offset in the file where a text line begins. Read that line, which is terminated by a newline character ('\n'), and print it to the standard output.


TEST
Run your program using the following command line:
./program TEST_DIR "spring" 0
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#include <regex.h>
#include <stdint.h>

#define MAX_LENGTH 409


//first is root name
//second is substring for file
//third is offset for the file


char* search_file(char *searching_dir, char *searched_string)
{
    DIR* dir;
    struct dirent *dirEntry;
    struct stat infoStruct;
    char name[MAX_LENGTH];
    regex_t regexSubString;

    //we opened the dir
    dir = opendir(searching_dir);
    if(dir == 0) {
        printf("ERROR\nCause : Couldnt open directory\n");
        return NULL;
    }

    //we validated the input 
    if(searched_string == NULL) {
        printf("ERROR\ncause: Invalid subString\n");
        return NULL;
    }

    //we constructed the pattern for the sub strung
    char pattern[MAX_LENGTH];
    snprintf(pattern, MAX_LENGTH, "%s", searched_string);

    //we validated the compilation of pattern into the regex
    int value = regcomp(&regexSubString, pattern, REG_EXTENDED);
    if(value != 0){
        printf("ERROR\n cause: Regex compilation failed\n");
        return NULL;
    }

    //while reading from the directory
    while((dirEntry = readdir(dir)) != 0){
        //ignore the usual directories
        if(strcmp(".", dirEntry->d_name)== 0 || strcmp("..", dirEntry->d_name)== 0){
            continue;
        }

        //reconstruct the whole path
        snprintf(name, MAX_LENGTH, "%s/%s", searching_dir, dirEntry->d_name);

        printf("Checking for :  %s\n", name);

        //if we got info abt the dir
        if(lstat(name, &infoStruct) == 0){

            if(S_ISREG(infoStruct.st_mode)){
                if(regexec(&regexSubString,dirEntry->d_name, 0, NULL, 0) == 0){
                    if(access(name, W_OK) == -1 && !access(name, R_OK) && access(name, X_OK) == -1){

                        int fd = 0;
                        fd = open(name, O_RDONLY);

                        if(fd<0){
                            printf("ERROR\n cause: Couldnt open file\n");
                            return NULL;
                        }

                        off_t size = lseek(fd, 0, SEEK_END);
                        if(size == -1){
                            printf("ERROR\n cause: lseek failed\n");
                            close(fd);
                            return NULL;
                        }

                        if(size > 23){
                            printf("SUCCESS\n FOUND FILE\n");
                            printf("its full path is : %s\n", name);
                            printf("its absolute size is : %ld\n\n", size);
                            close(fd);

                            char *result = malloc(strlen(name) + 1);
                            if (!result) return NULL;
                            strcpy(result, name);
                            return result;
                        }



                    }
                }
            }
            
            if(S_ISDIR(infoStruct.st_mode)){
                char* result = search_file(name,searched_string);
                if(result != NULL){
                    return result;
                }
            }
        }

    }




    return NULL;
}

int main(int argc, char **argv)
{

    struct stat st;

    char* searching_dir = NULL;
    char* searched_string = NULL;
    short offsetGiven = 0;
    char* filePath = NULL;

    if(argc >= 3){
        searching_dir = argv[1];
        searched_string = argv[2];
        offsetGiven = atoi(argv[3]);
    }

    filePath = search_file(searching_dir, searched_string);
    if(filePath == NULL){
        printf("ERROR\nNo such file found\n");
        return 0;
    }
    else{

        int fd = 0;
        fd = open(filePath, O_RDONLY);
        if(fd < 0){
            printf("ERROR\n cause: open file failed\n");
            return 0;
        }

        short offsetFromFile;

        off_t lseekVariable = lseek(fd, offsetGiven, SEEK_SET);
        if(lseekVariable == (off_t)-1){
            printf("ERROR\n");
        }

        if(read(fd, &offsetFromFile, 2) != 2){
            printf("ERROR\nCouldnt read frm file\n");
            return 0;
        }

        off_t lseekVariable2 = lseek(fd, offsetFromFile, SEEK_SET);
        if(lseekVariable2 == (off_t)-1){
            printf("ERROR\n");
        }

        char character = '0';
        while(read(fd, &character, 1) != 0){
            if(character == '\n'){
                printf("\ndone reading the line\n");
                return 0;
            }
            printf("%c", character);
        }


    }
    return 0;
}
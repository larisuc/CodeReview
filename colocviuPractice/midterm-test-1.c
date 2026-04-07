/*
1. Search the entire subtree whose root is given as the first command-line argument for a file that satisfies all of the following conditions:
    - its name contains the substring given as the second command-line argument;
    - OPTIONAL: its permissions includes "r--" for owner;
    - OPTIONAL: its size is greater than 1024 bytes.
Consider only the first file that matches these criteria. If such a file is found, print its absolute path and size. Otherwise, display an appropriate message indicating that no such file was found.

2. If a file was found in step 1, then, starting from the offset given as the third command-line argument (represented as an unsigned short), read a 2-byte integer from the file. This number represents the offset in the file where a text line begins. Read that line, which is terminated by a newline character ('\n'), and print it to the standard output.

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


char* search_file(char *searching_dir, char *searched_string)
{
    // TODO 

    return NULL;
}

int main(int argc, char **argv)
{
    // TODO

    return 0;
}

#include <stdio.h>
#include <string.h>

#define NOCHECKIN_STRING "nocheckin"

int str_contains(const char *string, const char *contains) {
    size_t string_length = strlen(string);
    size_t contains_length = strlen(contains);
    
    if (contains_length > string_length) return 0;
    
    for (int i = 0; i < string_length; i++) {
        if (string[i] != contains[0]) continue;
        if (contains_length == 1) return 1;
        // So if it's last symbol in string and contains length is more than 1 we can't go any further.
        if (i == string_length - 1) return 0;
        
        i += 1;
        for (int j = 1; j < contains_length; j++) {
            if (string[i] == contains[j]) {
                if (j == contains_length - 1) return 1; // So we're checked every contains symbol and did not exit this loop - that means contains is fully persist in string.
                
                i += 1;
                if (i >= string_length) return 0; // String ended before we've got through all of contains.
            } else {
                break;
            }
        }
    }
    
    return 0;
}

int main(int argc, char **args) { 
    if (argc < 2) {
        fprintf(stderr, "Not enough args!\n");
        return -1;
    }
    
    int total_nocheckin_count = 0;
    FILE *changed_files = fopen(args[1], "r");
    char file_name_buffer[1024] = {0};
    char file_content_buffer[2048] = {0};
    while (fgets(file_name_buffer, sizeof(file_name_buffer), changed_files)) {
        if (str_contains(file_name_buffer, "\n")) {
            file_name_buffer[strlen(file_name_buffer) - 1] = '\0';
        }
        FILE *file = fopen(file_name_buffer, "r");
        if (!file) {
            fprintf(stderr, "Could not open file in changed files: %s. Maybe it just was deleted, so ignore this message if everything works fine.\n", file_name_buffer);
            continue;  
        } 
        
        int nocheckin_count = 0;
        int line_number = 0;
        while (fgets(file_content_buffer, sizeof(file_content_buffer), file)) {
            line_number += 1;
            if (str_contains(file_content_buffer, NOCHECKIN_STRING)) {
                fprintf(stderr, "Found nocheckin in file %s. On line %d. Line: \n\t%s\n", file_name_buffer,  line_number, file_content_buffer);
                nocheckin_count += 1;
            }
        }
        
        total_nocheckin_count += nocheckin_count;
        if (nocheckin_count > 0) {
            fprintf(stderr, "Nocheckins in file %s: %d\n", file_name_buffer, nocheckin_count);
        }
    }
    
    if (total_nocheckin_count > 0) {
        fprintf(stderr, "Total nocheckins: %d\n", total_nocheckin_count);
        return -1;
    }
    
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>

void global_arg_validate(int argc){
    if (argc < 2){
        fprintf(stderr, "Too less arguments !! \n");
        exit(EXIT_FAILURE);
    }
}

void required_arg_validate(int argc, int req_argc){
    if(argc != req_argc){
        fprintf(stderr, "Please enter only the required arguments  !! \n");
        exit(EXIT_FAILURE);
    }
}

char* extract_basename(char* argv[]){
    int pathname_length = strlen(argv[2]);
    size_t length = 0;
    size_t basename_index = 0;

    for(int index = 0; index < pathname_length; index++){
        if(argv[2][index] == '/'){
            length = 0;
            basename_index = index + 1;
        }
        length++;  
    }

    char* basename_string = malloc( sizeof(char) * length+1);
    for(size_t index = 0; index < length; index++){
        basename_string[index] = argv[2][basename_index + index];
    }
    basename_string[length] = '\0';

    return basename_string;
    
}

char* generate_destination_pathname(char* argv[]){
    char *folder_string = "fstore-data/";
    char *base_name = extract_basename(argv);
    size_t total_space = strlen(folder_string) + 1 + strlen(base_name) + 1;
    char *destination_folder = malloc(total_space);
    for(size_t i = 0; i < strlen(folder_string); i++){
        destination_folder[i] = folder_string[i];
    }
    char *destination_pathname = strcat(destination_folder, base_name);
    return destination_pathname;
}



void put(int argc, char* argv[]){
    required_arg_validate(argc, 3);
    char *destination_pathname = generate_destination_pathname(argv);

    int fd_source = open(argv[2], O_RDONLY);
    if(fd_source == -1){
        fprintf(stderr,"Unable to open the file, please provide a valid pathname !! \n");
        exit(EXIT_FAILURE);
    }
    int file_size = lseek(fd_source, 0, SEEK_END);
    lseek(fd_source, 0, SEEK_SET);
    if(file_size == -1){
        fprintf(stderr,"An error occured with file operation !!\n");
        exit(EXIT_FAILURE);
    }
    char* buffer = malloc(file_size);
    
    if(read(fd_source, buffer, file_size) == -1){
        fprintf(stderr, "Unable to read the file !!\n");
        exit(EXIT_FAILURE);
    }

    int fd_destination = open(destination_pathname, O_RDWR | O_CREAT);
    if(fd_destination == -1){
        fprintf(stderr, "Unable to create the copy of the file !!\n");
        exit(EXIT_FAILURE);
    }
    if(write(fd_destination, buffer, file_size) == -1){
        fprintf(stderr, "Unable to copy the file contents !!\n");
        exit(EXIT_FAILURE);
    }

    free(buffer);
    close(fd_source);
    close(fd_destination);
}

void get(int argc, char* argv[]){
    required_arg_validate(argc, 3);
    char *destination_pathname = generate_destination_pathname(argv);
    int fd_source = open(destination_pathname, O_RDONLY);
    if(fd_source == -1){
        fprintf(stderr,"Unable to open the file, please provide a valid pathname !! \n");
        exit(EXIT_FAILURE);
    }
    int file_size = lseek(fd_source, 0, SEEK_END);
    lseek(fd_source, 0, SEEK_SET);
    if(file_size == -1){
        fprintf(stderr,"An error occured with file operation !!\n");
        exit(EXIT_FAILURE);
    }
    char* buffer = malloc(file_size);
    
    if(read(fd_source, buffer, file_size) == -1){
        fprintf(stderr, "Unable to read the file !!\n");
        exit(EXIT_FAILURE);
    }

    int fd_destination = open(extract_basename(argv), O_RDWR | O_CREAT);
    if(fd_destination == -1){
        fprintf(stderr, "Unable to create the copy of the file !!\n");
        exit(EXIT_FAILURE);
    }
    if(write(fd_destination, buffer, file_size) == -1){
        fprintf(stderr, "Unable to copy the file contents !!\n");
        exit(EXIT_FAILURE);
    }

    free(buffer);
    close(fd_source);
    close(fd_destination);

}

void list(int argc){
     required_arg_validate(argc, 2);
     DIR *dir_stream = opendir("fstore-data");
     if (dir_stream == NULL) {
        fprintf(stderr,"Unable to open directory !!\n");
        exit(EXIT_FAILURE);
    }

    struct dirent *entry;
    struct stat file_info;
    entry = readdir(dir_stream);
    entry = readdir(dir_stream);
    while((entry = readdir(dir_stream)) != NULL){
        if(stat(entry->d_name, &file_info) == 0){
            printf("%s \t", entry->d_name);
            printf("%lld Bytes\n", file_info.st_size);
        }
    }
    closedir(dir_stream);
}

void info(int argc, char* argv[]){
    required_arg_validate(argc, 3);
    char *destination_pathname = generate_destination_pathname(argv);
    struct stat file_info;
    if(stat(destination_pathname, &file_info) == 0){
        printf("%s \t", destination_pathname);
        printf("%lld Bytes\t", file_info.st_size);
    }

}

void remove_file(int argc, char* argv[]){
    required_arg_validate(argc, 3);
    char *destination_pathname = generate_destination_pathname(argv);
    if(unlink(destination_pathname) == -1){
        fprintf(stderr, "Unable to delete the file !!\n");
        exit(EXIT_FAILURE);
    }
}

void checksum(int argc, char* argv[]){
    required_arg_validate(argc, 3);
    char *destination_pathname = generate_destination_pathname(argv);
    int fd_source = open(destination_pathname, O_RDONLY);
    if(fd_source == -1){
        fprintf(stderr,"Unable to open the file, please provide a valid pathname !! \n");
        exit(EXIT_FAILURE);
    }
    int file_size = lseek(fd_source, 0, SEEK_END);
    lseek(fd_source, 0, SEEK_SET);
    if(file_size == -1){
        fprintf(stderr,"An error occured with file operation !!\n");
        exit(EXIT_FAILURE);
    }
    char* buffer = malloc(file_size);
    
    if(read(fd_source, buffer, file_size) == -1){
        fprintf(stderr, "Unable to read the file !!\n");
        exit(EXIT_FAILURE);
    }

    int checksum = 0;
    for(int index = 0; index < file_size; index++){
        checksum += buffer[index];
    }
    printf("The checksum value is : %d\n", checksum);
}

int main(int argc, char* argv[]){
    global_arg_validate(argc);
    
    if (!strcmp(argv[1], "put")){
        put(argc, argv);
        return 0; 

    } else if (!strcmp(argv[1], "get")){
        get(argc, argv);
        return 0;

    }else if (!strcmp(argv[1], "list")){
        list(argc);
        return 0;

    }else if (!strcmp(argv[1], "info")){
        info(argc, argv);
        return 0;

    }else if (!strcmp(argv[1], "remove_file")){
        remove_file(argc, argv);
        return 0;

    }else if (!strcmp(argv[1], "checksum")){
        checksum(argc, argv);
        return 0;

    }else {
        fprintf(stderr,"Unknown Argument Passed !! \n");
        exit(EXIT_FAILURE);
    }
    
    
    return 0;
}
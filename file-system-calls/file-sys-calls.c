#include<stdio.h>
#include<unistd.h>
#include<sys/stat.h>
#include<fcntl.h>

int main(){

    int fd;
    char *fileName = "test.txt";
    char buffer_write[] = "Hello world";
    char buffer_read[20];
    struct stat st;

    fd = open(fileName, O_CREAT | O_RDWR, 0644);
    if(fd == -1){
        perror("failed to create");
        return 1;
    }

    if(write(fd, buffer_write, sizeof(buffer_write)) == -1){
        perror("write error");
        close(fd);
        return 1;
    }

    if(lseek(fd, 0, SEEK_SET) == -1){
        perror("lseek error");
        close(fd);
        return 1;
    }

    int n = read(fd, buffer_read, sizeof(buffer_read) - 1);

    if(n == -1){
        perror("read error");
        close(fd);
        return 1;
    }
    buffer_read[n] = '\0';
    printf("read data is : %s\n", buffer_read);

    if(stat(fileName, &st) == -1){
        perror("stat error");
        close(fd);
        return 1;
    }


    printf("File uid: %ld\n",(long) st.st_uid);
    printf("File size: %ld\n",(long) st.st_size);
    printf("Inode: %ld\n", (long)st.st_ino);

    close(fd);

    return 0;

}
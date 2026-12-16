#include <sys/types.h>
#include <unistd.h>
#include <ctype.h>
#include <stdio.h>

int main() {
    char buf[1024];
    ssize_t size;

    while ((size = read(0, buf, sizeof(buf))) > 0) {
        for (ssize_t i = 0; i < size; i++) {
            buf[i] = toupper((unsigned char)buf[i]);
        }
        if (write(1, buf, size) != size) {
            printf("Can't write all string\n");
            return -1;
        }
    }
    
    if (size < 0) {
        printf("Can't read\n");
        return -1;
    }

    return 0;
}
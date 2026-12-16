#include <sys/types.h>
#include <unistd.h>
#include <ctype.h>
#include <stdio.h>

int main() {
    char in_buf[1024];
    char out_buf[1024];
    ssize_t size_read;

    while ((size_read = read(0, in_buf, sizeof(in_buf))) > 0) {
        ssize_t out_len = 0;
        
        for (ssize_t i = 0; i < size_read; i++) {
            if (!isdigit((unsigned char)in_buf[i])) {
                out_buf[out_len++] = in_buf[i];
            }
        }
        
        if (out_len > 0) {
            if (write(1, out_buf, out_len) != out_len) {
                printf("Can't write all string\n");
                return -1;
            }
        }
    }

    if (size_read < 0) {
        printf("Can't read\n");
        return -1;
    }

    return 0;
}
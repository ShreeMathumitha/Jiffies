#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main()
{
    int fd;
    int n;
    char buffer[100];

    fd = open("/dev/jiffies_dev", O_RDONLY);

    if(fd < 0)
    {
        perror("open");
        return 1;
    }

    n = read(fd, buffer, sizeof(buffer) - 1);

    if(n < 0)
    {
        perror("read");
        return 1;
    }

    buffer[n] = '\0';

    printf("%s", buffer);

    close(fd);

    return 0;
}

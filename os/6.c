#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <sys/wait.h>

#define FILE_NAME "shared_data_file"

struct shared_data
{
    int nums[5];
    int max;
    int min;
};

void signal_handler(int sig)
{
    if (sig == SIGUSR1)
    {
        printf("[Обработчик] Процесс %d получил сигнал SIGUSR1\n", getpid());
    }
    else if (sig == SIGUSR2)
    {
        printf("[Обработчик] Процесс %d получил сигнал SIGUSR2\n", getpid());
    }
}

int main()
{
    int fd = open(FILE_NAME, O_RDWR | O_CREAT | O_TRUNC, 0666);

    ftruncate(fd, sizeof(struct shared_data));

    struct shared_data *ptr = mmap(NULL, sizeof(struct shared_data), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

    struct sigaction act;
    memset(&act, 0, sizeof(act));
    act.sa_handler = signal_handler;

    sigset_t set;
    sigemptyset(&set);
    sigaddset(&set, SIGUSR1);
    sigaddset(&set, SIGUSR2);
    act.sa_mask = set;

    sigaction(SIGUSR1, &act, NULL);
    sigaction(SIGUSR2, &act, NULL);

    sigprocmask(SIG_BLOCK, &set, NULL);

    pid_t pid = fork();

    if (pid > 0)
    {
        printf("=== Родитель (PID %d) ===\n", getpid());
        printf("Введите 5 целых чисел:\n");
        for (int i = 0; i < 5; i++)
        {
            scanf("%d", &ptr->nums[i])
        }

        printf("Родитель передал числа: ");
        for (int i = 0; i < 5; i++)
        {
            printf("%d ", ptr->nums[i]);
        }
        printf("\n");

        printf("Родитель передает сигнал SIGUSR1 процессу %d...\n", pid);
        kill(pid, SIGUSR1);

        int sig;
        printf("Родитель ожидает сигнал SIGUSR2 от потомка...\n");
        sigwait(&set, &sig);
        printf("Родитель получил сигнал %d от потомка\n", sig);

        printf("Родитель получил от потомка: max = %d, min = %d\n", ptr->max, ptr->min);

        wait(NULL);

        munmap(ptr, sizeof(struct shared_data));
        close(fd);
        unlink(FILE_NAME);
    }
    else
    {
        int sig;
        printf("=== Потомок (PID %d) ===\n", getpid());

        printf("Потомок ожидает сигнал SIGUSR1 от родителя...\n");
        sigwait(&set, &sig);
        printf("Потомок получил сигнал %d от родителя\n", sig);

        int max_val = ptr->nums[0];
        int min_val = ptr->nums[0];
        for (int i = 1; i < 5; i++)
        {
            if (ptr->nums[i] > max_val)
                max_val = ptr->nums[i];
            if (ptr->nums[i] < min_val)
                min_val = ptr->nums[i];
        }

        ptr->max = max_val;
        ptr->min = min_val;

        printf("Потомок передал родителю: max = %d, min = %d\n", ptr->max, ptr->min);

        printf("Потомок передает сигнал SIGUSR2 процессу %d...\n", getppid());
        kill(getppid(), SIGUSR2);

        exit(0);
    }

    return 0;
}
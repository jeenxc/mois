
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>
#include <errno.h>

#define FILE_NAME "shared.txt"

// Структура для обмена данными
typedef struct
{
    int numbers[5];
    int min;
    int max;
} Data;

// Полная запись данных
int write_all(int fd, void *buffer, size_t size)
{
    size_t total = 0;
    ssize_t n;

    while (total < size)
    {
        n = write(fd, (char *)buffer + total, size - total);

        if (n < 0 && errno == EINTR)
            continue;

        if (n <= 0)
            return -1;

        total += n;
    }

    return 0;
}

// Полное чтение данных
int read_all(int fd, void *buffer, size_t size)
{
    size_t total = 0;
    ssize_t n;

    while (total < size)
    {
        n = read(fd, (char *)buffer + total, size - total);

        if (n < 0 && errno == EINTR)
            continue;

        if (n <= 0)
            return -1;

        total += n;
    }

    return 0;
}

int main()
{
    pid_t pid;
    int fd;
    int sig;
    int i;

    Data data;

    // Подготавливаем сигнал SIGUSR1
    sigset_t set;
    sigemptyset(&set);
    sigaddset(&set, SIGUSR1);

    // Блокируем сигнал до создания процессов
    if (sigprocmask(SIG_BLOCK, &set, NULL) == -1)
    {
        perror("sigprocmask");
        return 1;
    }

    // Создаём дочерний процесс
    pid = fork();

    if (pid < 0)
    {
        perror("fork");
        return 1;
    }

    // ДОЧЕРНИЙ ПРОЦЕСС
    if (pid == 0)
    {
        printf("Дочерний процесс запущен. PID = %d\n", getpid());

        // Ожидаем сигнал от родителя
        if (sigwait(&set, &sig) != 0)
        {
            fprintf(stderr, "Ошибка ожидания сигнала\n");
            exit(1);
        }

        printf("Дочерний процесс получил сигнал SIGUSR1\n");

        // Открываем общий файл для чтения и записи
        fd = open(FILE_NAME, O_RDWR);

        if (fd == -1)
        {
            perror("open");
            exit(1);
        }

        // Читаем данные из файла
        if (read_all(fd, &data, sizeof(Data)) == -1)
        {
            perror("read");
            close(fd);
            exit(1);
        }

        printf("Процесс %d получил числа: ",
               getpid());

        for (i = 0; i < 5; i++)
            printf("%d ", data.numbers[i]);

        printf("\n");

        // Находим минимальное и максимальное числа
        data.min = data.numbers[0];
        data.max = data.numbers[0];

        for (i = 1; i < 5; i++)
        {
            if (data.numbers[i] < data.min)
                data.min = data.numbers[i];

            if (data.numbers[i] > data.max)
                data.max = data.numbers[i];
        }

        // Возвращаем указатель в начало файла
        if (lseek(fd, 0, SEEK_SET) == -1)
        {
            perror("lseek");
            close(fd);
            exit(1);
        }

        // Записываем результаты в общий файл
        if (write_all(fd, &data, sizeof(Data)) == -1)
        {
            perror("write");
            close(fd);
            exit(1);
        }

        printf("Процесс %d передал родителю:\n", getpid());
        printf("Минимальное число: %d\n", data.min);
        printf("Максимальное число: %d\n", data.max);

        close(fd);

        exit(0);
    }

    // РОДИТЕЛЬСКИЙ ПРОЦЕСС
    else
    {
        printf("Родительский процесс. PID = %d\n", getpid());

        // Вводим пять чисел
        printf("Введите 5 целых чисел:\n");

        for (i = 0; i < 5; i++)
        {
            if (scanf("%d", &data.numbers[i]) != 1)
            {
                fprintf(stderr, "Ошибка ввода числа\n");
                kill(pid, SIGTERM);
                waitpid(pid, NULL, 0);
                return 1;
            }
        }

        // Открываем файл для записи
        fd = open(FILE_NAME, O_WRONLY | O_CREAT | O_TRUNC, 0666);

        if (fd == -1)
        {
            perror("open");
            kill(pid, SIGTERM);
            waitpid(pid, NULL, 0);
            return 1;
        }

        // Записываем пять чисел в общий файл
        if (write_all(fd, &data, sizeof(Data)) == -1)
        {
            perror("write");
            close(fd);
            kill(pid, SIGTERM);
            waitpid(pid, NULL, 0);
            return 1;
        }

        printf("Процесс %d передал числа: ",
               getpid());

        for (i = 0; i < 5; i++)
            printf("%d ", data.numbers[i]);

        printf("\n");

        close(fd);

        // Отправляем сигнал дочернему процессу
        printf("Родитель отправляет сигнал SIGUSR1\n");

        if (kill(pid, SIGUSR1) == -1)
        {
            perror("kill");
            waitpid(pid, NULL, 0);
            return 1;
        }

        // Ожидаем завершения дочернего процесса
        if (waitpid(pid, NULL, 0) == -1)
        {
            perror("waitpid");
            return 1;
        }

        // Открываем файл для чтения результатов
        fd = open(FILE_NAME, O_RDONLY);

        if (fd == -1)
        {
            perror("open");
            return 1;
        }

        // Получаем результаты от дочернего процесса
        if (read_all(fd, &data, sizeof(Data)) == -1)
        {
            perror("read");
            close(fd);
            return 1;
        }

        printf("Процесс %d получил результаты:\n", getpid());
        printf("Минимальное число: %d\n", data.min);
        printf("Максимальное число: %d\n", data.max);

        close(fd);
    }

    return 0;
}

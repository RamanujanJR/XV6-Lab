#include "kernel/types.h"
#include "user/user.h"

void sieve(int left_pipe_read_end) __attribute__((noreturn));

void sieve(int left_pipe_read_end) {
    int my_prime;
    int num_to_check;

    // Số đầu tiên nhận được luôn là số nguyên tố
    if (read(left_pipe_read_end, &my_prime, sizeof(my_prime)) == 0) {
        close(left_pipe_read_end);
        exit(0);
    }

    printf("prime %d\n", my_prime);

    // Tạo pipe mới
    int right_pipe[2];
    pipe(right_pipe);

    // Tạo tiến trình con
    if (fork() == 0) {
        close(right_pipe[1]);
        close(left_pipe_read_end);
        sieve(right_pipe[0]);
    } else {
        close(right_pipe[0]);
        // Đọc các số còn lại từ pipe bên trái
        while (read(left_pipe_read_end, &num_to_check, sizeof(num_to_check)) > 0) {
            // Nếu số đó không phải là bội số
            if (num_to_check % my_prime != 0) {
                // chuyển nó qua pipe bên phải
                write(right_pipe[1], &num_to_check, sizeof(num_to_check));
            }
        }

        close(left_pipe_read_end);
        close(right_pipe[1]);
        wait(0);
        exit(0);
    }
}

int main(int argc, char *argv[]) {
    int initial_pipe[2];
    pipe(initial_pipe);

    if (fork() == 0) {
        close(initial_pipe[1]);
        // Đọc từ pipe đầu tiên
        sieve(initial_pipe[0]);
        exit(0);
    } else {
        close(initial_pipe[0]);
        for (int i = 2; i <= 280; i++) {
            if (write(initial_pipe[1], &i, sizeof(i)) != sizeof(i)) {
                fprintf(2, "primes: initial write error\n");
                exit(1);
            }
        }
        close(initial_pipe[1]);
        wait(0);
        exit(0);
    }

    return 0;
}
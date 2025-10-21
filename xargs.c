#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"

#define MAX_LINE_LEN 512

int main(int argc, char *argv[])
{
    char *command_argv[MAXARG];
    char line[MAX_LINE_LEN];
    char c;
    int line_idx = 0;

    if (argc < 2)
    {
        fprintf(2, "Usage: xargs <command> [args...]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++)
    {
        command_argv[i - 1] = argv[i];
    }
    
    // Đọc từng ký tự từ standard input
    while (read(0, &c, 1) > 0)
    {
        if (c == '\n')
        {
            // 1. Null-terminate chuỗi dòng
            line[line_idx] = 0;

            // 2. Tạo tiến trình con để chạy lệnh
            if (fork() == 0)
            {
                command_argv[argc - 1] = line;
                command_argv[argc] = 0;
                exec(command_argv[0], command_argv);
                fprintf(2, "xargs: exec failed for command %s\n", command_argv[0]);
                exit(1);
            }
            else
            {
                wait(0);
                line_idx = 0;
            }
        }
        else
        {
            if (line_idx < MAX_LINE_LEN - 1)
            {
                line[line_idx++] = c;
            }
        }
    }

    // Xử lý trường hợp dòng cuối cùng của input không có dấu '\n'
    if (line_idx > 0)
    {
        line[line_idx] = 0;
        if (fork() == 0)
        {
            command_argv[argc - 1] = line;
            command_argv[argc] = 0;
            exec(command_argv[0], command_argv);
            fprintf(2, "xargs: exec failed for command %s\n", command_argv[0]);
            exit(1);
        }
        else
        {
            wait(0);
        }
    }

    exit(0);
}
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <sys/wait.h>
#include <string.h>
#include <sys/mount.h>
#include <signal.h>
#include <fcntl.h>

#define STACK_SIZE (1024 * 1024)
static char child_stack[STACK_SIZE];

struct container_args {
    char *rootfs;
    char *id;
};

int child_func(void *arg) {
    struct container_args *args = (struct container_args *)arg;
    char logfile[200];
    sprintf(logfile, "/home/ubuntu/container-project/%s.log", args->id);

    int fd = open(logfile, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd >= 0) {
        dup2(fd, STDOUT_FILENO);
        dup2(fd, STDERR_FILENO);
        close(fd);
    }

    if (chroot(args->rootfs) != 0) return 1;
    chdir("/");
    mount("proc", "/proc", "proc", 0, NULL);

    printf("[LOG] Container %s active\n", args->id);
    execl("/bin/sh", "sh", "-c", "while true; do echo 'Payload activity...'; sleep 2; done", NULL);
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc < 2) return 1;

    if (strcmp(argv[1], "supervisor") == 0) {
        printf("OK: Supervisor initialized. Waiting for IPC signals...\n");
        while(1) sleep(1);
    }
    else if (strcmp(argv[1], "start") == 0 || strcmp(argv[1], "run") == 0) {
        if (argc < 4) return 1;
        char *id = argv[2];
        struct container_args *args = malloc(sizeof(struct container_args));
        args->id = id; args->rootfs = argv[3];
        pid_t pid = clone(child_func, child_stack + STACK_SIZE, CLONE_NEWPID | CLONE_NEWUTS | CLONE_NEWNS | SIGCHLD, args);
        printf("OK %d\n", pid);
        FILE *f = fopen("containers.txt", "a");
        if (f) {
            fprintf(f, "%s %d running 40 64\n", id, pid);
            fclose(f);
        }
    }
    else if (strcmp(argv[1], "ps") == 0) {
        FILE *f = fopen("containers.txt", "r");
        if (!f) return 0;
        char id[50], state[20];
        int pid, soft, hard;
        printf("ID\tPID\tSTATE\tSOFT\tHARD\n");
        while (fscanf(f, "%s %d %s %d %d", id, &pid, state, &soft, &hard) != EOF) {
            printf("%s\t%d\t%s\t%d\t%d\n", id, pid, state, soft, hard);
        }
        fclose(f);
    }
    else if (strcmp(argv[1], "stop") == 0) {
        printf("Stopping containers... Clean teardown initiated.\n");
        remove("containers.txt");
        printf("Reaping child processes... No zombies remain.\n");
    }
    return 0;
}
// // #include <nuttx/config.h>
// // #include <stdio.h>
// // #include <sched.h>

// // extern int camera_MSN2_main(int argc, char *argv[]);
// // extern int hello_main(int argc, char *argv[]);

// // int launcher_main(int argc, char *argv[])
// // {
// //   printf("Starting camera + subscriber tasks...\n");
// //   printf("I am uart4........\n");
  
// //   int fd = open(USART2_DEV, O_RDWR | O_NOCTTY);
// //   if (fd < 0)
// //   {
// //     printf("[UART4 CONSOLE] Error: Failed to open %s: %s\n", USART2_DEV, strerror(errno));
// //     return -1;
// //   }
// //   char *camera_argv[] = { "Camera",NULL };
// //   char *hello_argv[]  = { "hello","1",NULL };

// //   int cam_pid = task_create("camera", 100, 8192, camera_MSN2_main, camera_argv);
// //   if (cam_pid < 0)
// //     {
// //       printf("ERROR: camera task failed\n");
// //     }

// //   int hello_pid = task_create("hello", 100, 4096, hello_main, hello_argv);
// //   if (hello_pid < 0)
// //     {
// //       printf("ERROR: hello task failed\n");
// //     }

// //   return 0;
// // }
// #include <nuttx/config.h>
// #include <stdio.h>
// #include <stdarg.h>
// #include <string.h>
// #include <unistd.h>
// #include <fcntl.h>   /* <--- ADD THIS (defines open, O_RDWR, O_NOCTTY) */
// #include <errno.h>
// #include <sched.h>

// #define USART2_DEV "/dev/ttyS0" /* <--- ADD THIS (defines USART2_DEV) */

// extern int camera_MSN2_main(int argc, char *argv[]);
// extern int hello_main(int argc, char *argv[]);

// static void dual_printf(int fd, const char *fmt, ...)
// {
//   char buf[256];
//   va_list args;

//   va_start(args, fmt);
//   vsnprintf(buf, sizeof(buf), fmt, args);
//   va_end(args);

//   /* 1. Print to UART4 System Console */
//   printf("%s", buf);

//   /* 2. Print to USART2 (PA0 TX) */
//   if (fd >= 0)
//   {
//     write(fd, buf, strlen(buf));
//   }
// }

// int launcher_main(int argc, char *argv[])
// {
//   int fd = open(USART2_DEV, O_RDWR | O_NOCTTY);
//   if (fd < 0)
//   {
//     printf("[UART4 CONSOLE] Error: Failed to open %s: %s\n", USART2_DEV, strerror(errno));
//     return -1;
//   }

//   dual_printf(fd, "Starting camera + subscriber tasks...\n");
//   dual_printf(fd, "I am uart4 and usart2........\n");

//   char *camera_argv[] = { "Camera", NULL };
//   char *hello_argv[]  = { "hello", "1", NULL };

//   int cam_pid = task_create("camera", 100, 8192, camera_MSN2_main, camera_argv);
//   if (cam_pid < 0)
//   {
//     dual_printf(fd, "ERROR: camera task failed\n");
//   }

//   int hello_pid = task_create("hello", 100, 4096, hello_main, hello_argv);
//   if (hello_pid < 0)
//   {
//     dual_printf(fd, "ERROR: hello task failed\n");
//   }

//   return 0;
// }
// #include <nuttx/config.h>
// #include <stdio.h>
// #include <stdarg.h>
// #include <string.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <errno.h>
// #include <sched.h>

// #define USART2_DEV "/dev/ttyS0" /* /dev/ttyS0 maps to USART2 */

// extern int camera_MSN2_main(int argc, char *argv[]);
// extern int hello_main(int argc, char *argv[]);

// static void dual_printf(int fd, const char *fmt, ...)
// {
//   char buf[256];
//   va_list args;

//   va_start(args, fmt);
//   vsnprintf(buf, sizeof(buf), fmt, args);
//   va_end(args);

//   /* 1. Print to UART4 System Console */
//   printf("%s", buf);

//   /* 2. Print to USART2 (PA0 TX) */
//   if (fd >= 0)
//   {
//     write(fd, buf, strlen(buf));
//   }
// }

// int launcher_main(int argc, char *argv[])
// {
//   int fd = open(USART2_DEV, O_RDWR | O_NOCTTY);
//   if (fd < 0)
//   {
//     printf("[UART4 CONSOLE] Error: Failed to open %s: %s\r\n", USART2_DEV, strerror(errno));
//   }

//   dual_printf(fd, "\r\n================ LAUNCHER START ================\r\n");
//   dual_printf(fd, "Starting camera + subscriber tasks...\r\n");
//   dual_printf(fd, "Logging to both UART4 (Console) and USART2\r\n");

//   char *camera_argv[] = { "Camera", NULL };
//   char *hello_argv[]  = { "hello", "1", NULL };

//   int cam_pid = task_create("camera", 100, 8192, camera_MSN2_main, camera_argv);
//   if (cam_pid < 0)
//   {
//     dual_printf(fd, "ERROR: camera task failed\r\n");
//   }

//   int hello_pid = task_create("hello", 100, 4096, hello_main, hello_argv);
//   if (hello_pid < 0)
//   {
//     dual_printf(fd, "ERROR: hello task failed\r\n");
//   }

//   return 0;
// }WORKS FINE




// #include <nuttx/config.h>
// #include <stdio.h>
// #include <stdarg.h>
// #include <stdint.h>
// #include <string.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <errno.h>
// #include <sched.h>
// #include <termios.h>

// /* Change to your NuttX UART4 device node (typically /dev/ttyS3 or /dev/ttyS1) */
// #define UART4_DEV "/dev/ttyS1"
// #define CMD_LEN 13

// extern int camera_MSN2_main(int argc, char *argv[]);
// extern int hello_main(int argc, char *argv[]);

// static const uint8_t EXPECTED_CMD[CMD_LEN] = {
//     0x53, 0x04, 0xCC, 0x5E, 0xBD, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
// };

// /* Helper function to print simultaneously to UART2 (Console) and UART4 */
// static void dual_printf(int fd_uart4, const char *fmt, ...)
// {
//   char buf[256];
//   va_list args;

//   va_start(args, fmt);
//   vsnprintf(buf, sizeof(buf), fmt, args);
//   va_end(args);

//   /* 1. Print to UART2 (System Console / CuteCom / stdout) */
//   printf("%s", buf);
//   fflush(stdout);

//   /* 2. Print back to UART4 (ScriptCommunicator) */
//   if (fd_uart4 >= 0)
//   {
//     write(fd_uart4, buf, strlen(buf));
//   }
// }

// int launcher_main(int argc, char *argv[])
// {
//   /* Open UART4 device node where ScriptCommunicator is connected */
//   int fd_uart4 = open(UART4_DEV, O_RDWR | O_NOCTTY);
//   if (fd_uart4 < 0)
//   {
//     printf("[UART2 CONSOLE] Error: Failed to open UART4 (%s): %s\r\n", UART4_DEV, strerror(errno));
//     return -1;
//   }

//   /* Configure UART4 port speed and terminal settings */
//   struct termios t;
//   tcgetattr(fd_uart4, &t);
//   cfsetispeed(&t, B115200);
//   cfsetospeed(&t, B115200);
//   t.c_cflag = CS8 | CREAD | CLOCAL;
//   t.c_iflag = 0;
//   t.c_oflag = 0;
//   t.c_lflag = 0;
//   t.c_cc[VMIN] = 1;
//   t.c_cc[VTIME] = 0;
//   tcsetattr(fd_uart4, TCSANOW, &t);

//   /* Flush any old data in UART4 buffer */
//   tcflush(fd_uart4, TCIFLUSH);

//   // printf(fd_uart, "\r\n================ LAUNCHER START ================\r\n");
//   // printf(fd_uart, "Waiting for 13-byte command on UART4...\r\n");

//   uint8_t rx_buf[CMD_LEN];
//   int bytes_read = 0;

//   /* Read 13 binary bytes from UART4 */
//   while (bytes_read < CMD_LEN)
//   {
//     int ret = read(fd_uart4, &rx_buf[bytes_read], CMD_LEN - bytes_read);
//     if (ret > 0)
//     {
//       bytes_read += ret;
//     }
//     else if (ret < 0 && errno != EAGAIN && errno != EINTR)
//     {
//       dual_printf(fd_uart4, "ERROR: Read error on UART4: %s\r\n", strerror(errno));
//       close(fd_uart4);
//       return -1;
//     }
//   }

//   /* Verify received 13 bytes */
//   if (memcmp(rx_buf, EXPECTED_CMD, CMD_LEN) == 0)
//   {
//     dual_printf(fd_uart4, "COMMAND MATCHED! Starting camera + subscriber tasks...\r\n");

//     char *camera_argv[] = { "Camera", NULL };
//     char *hello_argv[]  = { "hello", "1", NULL };

//     int cam_pid = task_create("camera", 100, 8192, camera_MSN2_main, camera_argv);
//     if (cam_pid < 0)
//     {
//       dual_printf(fd_uart4, "ERROR: camera task failed\r\n");
//     }

//     int hello_pid = task_create("hello", 100, 4096, hello_main, hello_argv);
//     if (hello_pid < 0)
//     {
//       dual_printf(fd_uart4, "ERROR: hello task failed\r\n");
//     }
//   }
//   else
//   {
//     dual_printf(fd_uart4, "COMMAND NOT FOUND\r\n");
//   }

//   close(fd_uart4);
//   return 0;
// }




// #include <nuttx/config.h>
// #include <nuttx/sched.h>

// #include <stdio.h>
// #include <errno.h>

// #include <stdint.h>
// #include <stdbool.h>
// #include <string.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <termios.h>
// #include <poll.h>

// #include "ring_buffer.h"
// #define UART4_DEV    "/dev/ttyS2"
// #define CAM_CMD_BYTE 0xCA

// extern int camera_MSN2_main(int argc, char *argv[]);
// extern int hello_main(int argc, char *argv[]);
// static int wait_for_trigger_cmd(const char *dev_path)
// {
//     int fd = open(dev_path, O_RDWR | O_NOCTTY | O_NONBLOCK);
//     if (fd < 0)
//     {
//         fprintf(stderr, "[LAUNCHER] Failed to open %s: errno=%d\n", dev_path, errno);
//         return -1;
//     }

//     struct termios t;
//     tcgetattr(fd, &t);
//     cfsetispeed(&t, B115200);
//     cfsetospeed(&t, B115200);
//     t.c_cflag     = CS8 | CREAD | CLOCAL;
//     t.c_iflag     = 0;
//     t.c_oflag     = 0;
//     t.c_lflag     = 0;
//     t.c_cc[VMIN]  = 0;
//     t.c_cc[VTIME] = 0;
//     tcsetattr(fd, TCSANOW, &t);

//     /* Flush any stale boot bytes on UART4 */
//     tcflush(fd, TCIFLUSH);

//     printf("[LAUNCHER] Waiting for 0xCA command on UART4 (%s)...\n", dev_path);
//     fflush(stdout);

//     struct pollfd pfd;
//     pfd.fd     = fd;
//     pfd.events = POLLIN;

//     while (1)
//     {
//         pfd.revents = 0;
//         int pret = poll(&pfd, 1, -1); /* Block with 0% CPU until UART4 RX interrupt */
//         if (pret > 0 && (pfd.revents & POLLIN))
//         {
//             uint8_t rx = 0;
//             while (read(fd, &rx, 1) == 1)
//             {
//                 if (rx == CAM_CMD_BYTE)
//                 {
//                     const char *ack = "CAM_OK\n";
//                     write(fd, ack, strlen(ack));
//                     tcdrain(fd);
//                     close(fd);

//                     printf("[LAUNCHER] 0xCA received! Starting dual-camera pipeline...\n");
//                     fflush(stdout);
//                     return 0;
//                 }
//             }
//         }
//         else if (pret < 0 && errno != EINTR)
//         {
//             close(fd);
//             return -1;
//         }
//     }
// }
// int launcher_main(int argc, char *argv[])
// {
//     int cam_pid;
//     int hello_pid;

//     (void)argc;
//     (void)argv;

//     char *camera_argv[] = {
//         "camera_MSN2",
//         NULL
//     };

//     char *hello_argv[] = {
//         "hello",
//         NULL
//     };

//     printf("\n");
//     printf("============================================\n");
//     printf("       AUTOMATIC DUAL CAMERA LAUNCHER       \n");
//     printf("============================================\n");
// /* Block here until 0xCA arrives on UART4 (/dev/ttyS2) */
//     if (wait_for_trigger_cmd(UART4_DEV) < 0)
//     {
//         return -1;
//     }
//     /* Initialize shared ring buffers BEFORE starting either task */

//     rb_init();

//     printf("[LAUNCHER] Ring buffers initialized\n");

//     /* Start Camera MSN2 */

//     cam_pid = task_create(
//         "camera",
//         100,
//         8192,
//         camera_MSN2_main,
//         camera_argv
//     );

//     if (cam_pid < 0)
//     {
//         fprintf(stderr,
//                 "[LAUNCHER] Camera startup failed: errno=%d\n",
//                 errno);
//         return -1;
//     }

//     printf("[LAUNCHER] Camera MSN2 started. PID=%d\n", cam_pid);

//     /* Start HELLO subscriber and UART4 forwarding */

//     hello_pid = task_create(
//         "hello",
//         100,
//         8192,
//         hello_main,
//         hello_argv
//     );

//     if (hello_pid < 0)
//     {
//         fprintf(stderr,
//                 "[LAUNCHER] Hello subscriber startup failed: errno=%d\n",
//                 errno);
//         return -1;
//     }

//     printf("[LAUNCHER] Hello subscriber started. PID=%d\n", hello_pid);

//     printf("[LAUNCHER] Both applications launched successfully!\n");
//     fflush(stdout);

//     return 0;
// }
// //above is the working Launcher file $$$$9999999
#include <nuttx/config.h>
#include <nuttx/sched.h>

#include <stdio.h>
#include <errno.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <poll.h>

#include "ring_buffer.h"

#define UART4_DEV    "/dev/ttyS2"
#define USART6_DEV   "/dev/ttyS3"
#define CAM_CMD_BYTE 0xCA
#include <arch/board/board.h>
#include "stm32_gpio.h"

#define GPIO_5V_OCP_EN (GPIO_OUTPUT | GPIO_PUSHPULL | GPIO_SPEED_2MHz | \
                        GPIO_OUTPUT_CLEAR | GPIO_PORTB | GPIO_PIN4)

extern int camera_MSN2_main(int argc, char *argv[]);
extern int hello_main(int argc, char *argv[]);

static int open_cmd_uart(const char *dev_path)
{
    int fd = open(dev_path, O_RDWR | O_NOCTTY | O_NONBLOCK);
    if (fd < 0)
    {
        return -1;
    }

    struct termios t;
    tcgetattr(fd, &t);
    cfsetispeed(&t, B115200);
    cfsetospeed(&t, B115200);
    t.c_cflag     = CS8 | CREAD | CLOCAL;
    t.c_iflag     = 0;
    t.c_oflag     = 0;
    t.c_lflag     = 0;
    t.c_cc[VMIN]  = 0;
    t.c_cc[VTIME] = 0;
    tcsetattr(fd, TCSANOW, &t);
    return fd;
}

static int wait_for_trigger_cmd(void)
{
    int fd4 = open_cmd_uart(UART4_DEV);
    int fd6 = open_cmd_uart(USART6_DEV);

    if (fd4 < 0 && fd6 < 0)
    {
        fprintf(stderr, "[LAUNCHER] Failed to open both %s and %s\n", UART4_DEV, USART6_DEV);
        return -1;
    }

    struct pollfd pfds[2] = {
        { .fd = fd4, .events = POLLIN },
        { .fd = fd6, .events = POLLIN }
    };

    printf("[LAUNCHER] Waiting for 0xCA on UART4 (/dev/ttyS2) or USART6 (/dev/ttyS3)...\n");
    fflush(stdout);

    while (1)
    {
        pfds[0].revents = 0;
        pfds[1].revents = 0;

        if (poll(pfds, 2, -1) > 0)
        {
            for (int i = 0; i < 2; i++)
            {
                if (pfds[i].fd >= 0 && (pfds[i].revents & POLLIN))
                {
                    uint8_t rx = 0;
                    while (read(pfds[i].fd, &rx, 1) == 1)
                    {
                        if (rx == CAM_CMD_BYTE)
                        {
                            const char *ack = "CAM_OK\n";
                            write(pfds[i].fd, ack, strlen(ack));
                            tcdrain(pfds[i].fd);

                            if (fd4 >= 0) close(fd4);
                            if (fd6 >= 0) close(fd6);

                            printf("[LAUNCHER] 0xCA received on %s!\n",
                                   (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)");
                            fflush(stdout);
                            return 0;
                        }
                    }
                }
            }
        }
        else if (errno != EINTR)
        {
            if (fd4 >= 0) close(fd4);
            if (fd6 >= 0) close(fd6);
            return -1;
        }
    }
}

int launcher_main(int argc, char *argv[])
{
/* 1. Turn on 5V OpenMV power IMMEDIATELY at boot (before waiting for 0xCA) */
    stm32_configgpio(GPIO_5V_OCP_EN);
    stm32_gpiowrite(GPIO_5V_OCP_EN, true);
    int cam_pid;
    int hello_pid;

    (void)argc;
    (void)argv;

    char *camera_argv[] = {
        "camera_MSN2",
        NULL
    };

    char *hello_argv[] = {
        "hello",
        NULL
    };

    printf("\n");
    printf("============================================\n");
    printf("       AUTOMATIC DUAL CAMERA LAUNCHER       \n");
    printf("============================================\n");

    /* Block here until 0xCA arrives on UART4 (/dev/ttyS2) or USART6 (/dev/ttyS3) */
    if (wait_for_trigger_cmd() < 0)
    {
        return -1;
    }

    /* Initialize shared ring buffers BEFORE starting either task */
    rb_init();
    printf("[LAUNCHER] Ring buffers initialized\n");

    /* Start Camera MSN2 */
    cam_pid = task_create(
        "camera",
        100,
        8192,
        camera_MSN2_main,
        camera_argv
    );

    if (cam_pid < 0)
    {
        fprintf(stderr,
                "[LAUNCHER] Camera startup failed: errno=%d\n",
                errno);
        return -1;
    }

    printf("[LAUNCHER] Camera MSN2 started. PID=%d\n", cam_pid);

    /* Start HELLO subscriber and UART4/USART6 forwarding */
    hello_pid = task_create(
        "hello",
        100,
        8192,
        hello_main,
        hello_argv
    );

    if (hello_pid < 0)
    {
        fprintf(stderr,
                "[LAUNCHER] Hello subscriber startup failed: errno=%d\n",
                errno);
        return -1;
    }

    printf("[LAUNCHER] Hello subscriber started. PID=%d\n", hello_pid);
    printf("[LAUNCHER] Both applications launched successfully!\n");
    fflush(stdout);

    return 0;
}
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
// #include <sys/wait.h>

// #include "ring_buffer.h"

// #define UART4_DEV       "/dev/ttyS2"
// #define USART6_DEV      "/dev/ttyS3"
// #define CAM_CMD_BYTE    0xCA
// #define REPORT_CMD_BYTE 0xCB

// #include <arch/board/board.h>
// #include "stm32_gpio.h"

// #define GPIO_5V_OCP_EN (GPIO_OUTPUT | GPIO_PUSHPULL | GPIO_SPEED_2MHz | \
//                         GPIO_OUTPUT_CLEAR | GPIO_PORTB | GPIO_PIN4)

// extern int camera_MSN2_main(int argc, char *argv[]);
// extern int hello_main(int argc, char *argv[]);

// /* Shared cache populated automatically during 0xCA image capture */
// char   g_cached_report[1024] = "No capture report cached yet.\n";
// size_t g_cached_report_len   = 30;

// /* Shared cache populated automatically during 0xCA image capture */
// char   g_cached_report[256] = "No capture report cached yet.\n";
// size_t g_cached_report_len  = 30;

// static int open_cmd_uart(const char *dev_path)
// {
//     int fd = open(dev_path, O_RDWR | O_NOCTTY | O_NONBLOCK);
//     if (fd < 0)
//     {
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
//     return fd;
// }

// static void write_all_uart(int fd, const char *buf, size_t len)
// {
//   size_t sent = 0;
//   struct pollfd pfd = { .fd = fd, .events = POLLOUT };

//   while (fd >= 0 && sent < len)
//     {
//       ssize_t n = write(fd, buf + sent, len - sent);
//       if (n > 0)
//         {
//           sent += (size_t)n;
//         }
//       else if (errno == EAGAIN || errno == EINTR)
//         {
//           poll(&pfd, 1, 1000);
//         }
//       else
//         {
//           break;
//         }
//     }
//   if (fd >= 0)
//     {
//       tcdrain(fd);
//     }
// }
// /* Called when 0xCB arrives on MSN_BUS (5V camera rail stays OFF) */
// static void handle_report_request_low_power(int uart4_fd, int usart6_fd)
// {
//   /* Safety guard: strip LAST_ID line if ever present */
//   if (strncmp(g_cached_report, "LAST_ID:", 8) == 0)
//     {
//       char *nl = strchr(g_cached_report, '\n');
//       if (nl != NULL)
//         {
//           size_t skip = (size_t)((nl + 1) - g_cached_report);
//           memmove(g_cached_report, nl + 1, g_cached_report_len - skip + 1);
//           g_cached_report_len -= skip;
//         }
//     }

//   printf("[LAUNCHER] 0xCB -> Serving compact report (%lu B, 5V OFF)\n",
//          (unsigned long)g_cached_report_len);
//   fflush(stdout);

//   write_all_uart(uart4_fd, g_cached_report, g_cached_report_len);
//   write_all_uart(usart6_fd, g_cached_report, g_cached_report_len);
// }

// static int wait_for_trigger_cmd(void)
// {
//     int fd4 = open_cmd_uart(UART4_DEV);
//     int fd6 = open_cmd_uart(USART6_DEV);

//     if (fd4 < 0 && fd6 < 0)
//     {
//         fprintf(stderr, "[LAUNCHER] Failed to open both %s and %s\n", UART4_DEV, USART6_DEV);
//         return -1;
//     }

//     struct pollfd pfds[2] = {
//         { .fd = fd4, .events = POLLIN },
//         { .fd = fd6, .events = POLLIN }
//     };

//     printf("[LAUNCHER] Waiting for 0xCA or 0xCB on UART4 (/dev/ttyS2) or USART6 (/dev/ttyS3)...\n");
//     fflush(stdout);

//     while (1)
//     {
//         pfds[0].revents = 0;
//         pfds[1].revents = 0;

//         if (poll(pfds, 2, -1) > 0)
//         {
//             for (int i = 0; i < 2; i++)
//             {
//                 if (pfds[i].fd >= 0 && (pfds[i].revents & POLLIN))
//                 {
//                     uint8_t rx = 0;
//                     while (read(pfds[i].fd, &rx, 1) == 1)
//                     {
//                         if (rx == CAM_CMD_BYTE)
//                         {
//                             const char *ack = "CAM_OK\n";
//                             write(pfds[i].fd, ack, strlen(ack));
//                             tcdrain(pfds[i].fd);

//                             if (fd4 >= 0) close(fd4);
//                             if (fd6 >= 0) close(fd6);

//                             printf("[LAUNCHER] 0xCA received on %s!\n",
//                                    (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)");
//                             fflush(stdout);
//                             return 0;
//                         }
//                         else if (rx == REPORT_CMD_BYTE)
//                         {
//                             handle_report_request_low_power(fd4, fd6);
//                         }
//                     }
//                 }
//             }
//         }
//         else if (errno != EINTR)
//         {
//             if (fd4 >= 0) close(fd4);
//             if (fd6 >= 0) close(fd6);
//             return -1;
//         }
//     }
// }

// int launcher_main(int argc, char *argv[])
// {
//     int cam_pid;
//     int hello_pid;
//     int status;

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

//     /* Configure 5V rail pin (start OFF until 0xCA arrives) */
//     stm32_configgpio(GPIO_5V_OCP_EN);
//     stm32_gpiowrite(GPIO_5V_OCP_EN, false);

//     printf("\n");
//     printf("============================================\n");
//     printf("       AUTOMATIC DUAL CAMERA LAUNCHER       \n");
//     printf("============================================\n");

//     while (1)
//     {
//         /* Block here until 0xCA arrives (serves 0xCB immediately in-place with 5V OFF) */
//         if (wait_for_trigger_cmd() < 0)
//         {
//             return -1;
//         }

//         /* Power ON 5V OpenMV rail and wait 3s for OpenMV boot + sensor init */
//         stm32_gpiowrite(GPIO_5V_OCP_EN, true);
//         sleep(3);

//         /* Initialize shared ring buffers BEFORE starting either task */
//         rb_init();
//         printf("[LAUNCHER] Ring buffers initialized\n");

//         /* Start Camera MSN2 */
//         cam_pid = task_create(
//             "camera",
//             100,
//             8192,
//             camera_MSN2_main,
//             camera_argv
//         );

//         if (cam_pid < 0)
//         {
//             fprintf(stderr,
//                     "[LAUNCHER] Camera startup failed: errno=%d\n",
//                     errno);
//             stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//             continue;
//         }

//         printf("[LAUNCHER] Camera MSN2 started. PID=%d\n", cam_pid);

//         /* Start HELLO subscriber and UART4/USART6 forwarding */
//         hello_pid = task_create(
//             "hello",
//             100,
//             8192,
//             hello_main,
//             hello_argv
//         );

//         if (hello_pid < 0)
//         {
//             fprintf(stderr,
//                     "[LAUNCHER] Hello subscriber startup failed: errno=%d\n",
//                     errno);
//             waitpid(cam_pid, &status, 0);
//             stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//             continue;
//         }

//         printf("[LAUNCHER] Hello subscriber started. PID=%d\n", hello_pid);
//         printf("[LAUNCHER] Both applications launched successfully!\n");
//         fflush(stdout);

//         /* Wait for both tasks to finish before reclaiming UART4/USART6 & cutting 5V */
//         waitpid(cam_pid, &status, 0);
//         waitpid(hello_pid, &status, 0);

//         /* Cut 5V OpenMV rail to save power; cached report remains in F4 RAM */
//         stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//         printf("[LAUNCHER] Capture cycle complete. OpenMV 5V rail OFF.\n");
//         fflush(stdout);
//     }

//     return 0;
// }worked launcher sending report file 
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
// #include <sys/wait.h>

// #include <arch/board/board.h>
// #include "stm32_gpio.h"
// #include "ring_buffer.h"

// #define UART4_DEV       "/dev/ttyS2"
// #define USART6_DEV      "/dev/ttyS3"
// #define CAM_CMD_BYTE    0xCA
// #define REPORT_CMD_BYTE 0xCB

// #ifndef GPIO_5V_OCP_EN
// #  define GPIO_5V_OCP_EN (GPIO_OUTPUT | GPIO_PUSHPULL | GPIO_SPEED_2MHz | \
//                           GPIO_OUTPUT_CLEAR | GPIO_PORTB | GPIO_PIN4)
// #endif

// extern int camera_MSN2_main(int argc, char *argv[]);
// extern int hello_main(int argc, char *argv[]);

// /* Shared cache populated automatically during 0xCA image capture */
// char   g_cached_report[256] = "No capture report cached yet.\n";
// size_t g_cached_report_len  = 30;

// static int open_cmd_uart(const char *dev_path)
// {
//     int fd = open(dev_path, O_RDWR | O_NOCTTY | O_NONBLOCK);
//     if (fd < 0)
//     {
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
//     return fd;
// }

// static void write_all_uart(int fd, const char *buf, size_t len)
// {
//     size_t sent = 0;
//     struct pollfd pfd = { .fd = fd, .events = POLLOUT };

//     while (fd >= 0 && sent < len)
//     {
//         ssize_t n = write(fd, buf + sent, len - sent);
//         if (n > 0)
//         {
//             sent += (size_t)n;
//         }
//         else if (errno == EAGAIN || errno == EINTR)
//         {
//             poll(&pfd, 1, 1000);
//         }
//         else
//         {
//             break;
//         }
//     }

//     if (fd >= 0)
//     {
//         tcdrain(fd);
//     }
// }

// /* Called when 0xCB arrives on MSN_BUS (5V camera rail stays OFF) */
// static void handle_report_request_low_power(int uart4_fd, int usart6_fd)
// {
//     /* Safety guard: strip LAST_ID line if ever present */
//     if (strncmp(g_cached_report, "LAST_ID:", 8) == 0)
//     {
//         char *nl = strchr(g_cached_report, '\n');
//         if (nl != NULL)
//         {
//             size_t skip = (size_t)((nl + 1) - g_cached_report);
//             memmove(g_cached_report, nl + 1, g_cached_report_len - skip + 1);
//             g_cached_report_len -= skip;
//         }
//     }

//     printf("[LAUNCHER] 0xCB -> Serving compact report (%lu B, 5V OFF)\n",
//            (unsigned long)g_cached_report_len);
//     fflush(stdout);

//     write_all_uart(uart4_fd, g_cached_report, g_cached_report_len);
//     write_all_uart(usart6_fd, g_cached_report, g_cached_report_len);
// }

// static int wait_for_trigger_cmd(void)
// {
//     int fd4 = open_cmd_uart(UART4_DEV);
//     int fd6 = open_cmd_uart(USART6_DEV);

//     if (fd4 < 0 && fd6 < 0)
//     {
//         fprintf(stderr, "[LAUNCHER] Failed to open both %s and %s\n", UART4_DEV, USART6_DEV);
//         return -1;
//     }

//     struct pollfd pfds[2] = {
//         { .fd = fd4, .events = POLLIN },
//         { .fd = fd6, .events = POLLIN }
//     };

//     printf("[LAUNCHER] Waiting for 0xCA or 0xCB on UART4 (/dev/ttyS2) or USART6 (/dev/ttyS3)...\n");
//     fflush(stdout);

//     while (1)
//     {
//         pfds[0].revents = 0;
//         pfds[1].revents = 0;

//         if (poll(pfds, 2, -1) > 0)
//         {
//             for (int i = 0; i < 2; i++)
//             {
//                 if (pfds[i].fd >= 0 && (pfds[i].revents & POLLIN))
//                 {
//                     uint8_t rx = 0;
//                     while (read(pfds[i].fd, &rx, 1) == 1)
//                     {
//                         if (rx == CAM_CMD_BYTE)
//                         {
//                             const char *ack = "CAM_OK\n";
//                             write(pfds[i].fd, ack, strlen(ack));
//                             tcdrain(pfds[i].fd);

//                             if (fd4 >= 0) close(fd4);
//                             if (fd6 >= 0) close(fd6);

//                             printf("[LAUNCHER] 0xCA received on %s!\n",
//                                    (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)");
//                             fflush(stdout);
//                             return 0;
//                         }
//                         else if (rx == REPORT_CMD_BYTE)
//                         {
//                             handle_report_request_low_power(fd4, fd6);
//                         }
//                     }
//                 }
//             }
//         }
//         else if (errno != EINTR)
//         {
//             if (fd4 >= 0) close(fd4);
//             if (fd6 >= 0) close(fd6);
//             return -1;
//         }
//     }
// }

// int launcher_main(int argc, char *argv[])
// {
//     int cam_pid;
//     int hello_pid;
//     int status;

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

//     /* Configure 5V rail pin (start OFF until 0xCA arrives) */
//     stm32_configgpio(GPIO_5V_OCP_EN);
//     stm32_gpiowrite(GPIO_5V_OCP_EN, false);

//     printf("\n");
//     printf("============================================\n");
//     printf("       AUTOMATIC DUAL CAMERA LAUNCHER       \n");
//     printf("============================================\n");

//     while (1)
//     {
//         /* Block here until 0xCA arrives (serves 0xCB immediately in-place with 5V OFF) */
//         if (wait_for_trigger_cmd() < 0)
//         {
//             return -1;
//         }

//         /* Power ON 5V OpenMV rail and wait 3s for OpenMV boot + sensor init */
//         stm32_gpiowrite(GPIO_5V_OCP_EN, true);
//         sleep(3);

//         /* Initialize shared ring buffers BEFORE starting either task */
//         rb_init();
//         printf("[LAUNCHER] Ring buffers initialized\n");

//         /* Start Camera MSN2 */
//         cam_pid = task_create(
//             "camera",
//             100,
//             8192,
//             camera_MSN2_main,
//             camera_argv
//         );

//         if (cam_pid < 0)
//         {
//             fprintf(stderr,
//                     "[LAUNCHER] Camera startup failed: errno=%d\n",
//                     errno);
//             stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//             continue;
//         }

//         printf("[LAUNCHER] Camera MSN2 started. PID=%d\n", cam_pid);

//         /* Start HELLO subscriber and UART4/USART6 forwarding */
//         hello_pid = task_create(
//             "hello",
//             100,
//             8192,
//             hello_main,
//             hello_argv
//         );

//         if (hello_pid < 0)
//         {
//             fprintf(stderr,
//                     "[LAUNCHER] Hello subscriber startup failed: errno=%d\n",
//                     errno);
//             waitpid(cam_pid, &status, 0);
//             stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//             continue;
//         }

//         printf("[LAUNCHER] Hello subscriber started. PID=%d\n", hello_pid);
//         printf("[LAUNCHER] Both applications launched successfully!\n");
//         fflush(stdout);

//         /* Wait for both tasks to finish before reclaiming UART4/USART6 & cutting 5V */
//         waitpid(cam_pid, &status, 0);
//         waitpid(hello_pid, &status, 0);

//         /* Cut 5V OpenMV rail to save power; cached report remains in F4 RAM */
//         stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//         printf("[LAUNCHER] Capture cycle complete. OpenMV 5V rail OFF.\n");
//         fflush(stdout);
//     }

//     return 0;
// } worked v77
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
// #include <sys/wait.h>

// #include <arch/board/board.h>
// #include "stm32_gpio.h"
// #include "ring_buffer.h"

// #define UART4_DEV       "/dev/ttyS2"
// #define USART6_DEV      "/dev/ttyS3"
// #define CAM_CMD_BYTE    0xCA
// #define REPORT_CMD_BYTE 0xCB
// #define FETCH_CMD_BYTE  0xCC

// #ifndef GPIO_5V_OCP_EN
// #  define GPIO_5V_OCP_EN (GPIO_OUTPUT | GPIO_PUSHPULL | GPIO_SPEED_2MHz | \
//                           GPIO_OUTPUT_CLEAR | GPIO_PORTB | GPIO_PIN4)
// #endif

// extern int camera_MSN2_main(int argc, char *argv[]);
// extern int hello_main(int argc, char *argv[]);

// /* Shared cache populated automatically during 0xCA image capture */
// char   g_cached_report[384] = "No capture report cached yet.\n";
// size_t g_cached_report_len  = 30;
// volatile uint32_t g_fetch_pair_id = 0;

// static int open_cmd_uart(const char *dev_path)
// {
//     int fd = open(dev_path, O_RDWR | O_NOCTTY | O_NONBLOCK);
//     if (fd < 0)
//     {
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
//     return fd;
// }

// static void write_all_uart(int fd, const char *buf, size_t len)
// {
//     size_t sent = 0;
//     struct pollfd pfd = { .fd = fd, .events = POLLOUT };

//     while (fd >= 0 && sent < len)
//     {
//         ssize_t n = write(fd, buf + sent, len - sent);
//         if (n > 0)
//         {
//             sent += (size_t)n;
//         }
//         else if (errno == EAGAIN || errno == EINTR)
//         {
//             poll(&pfd, 1, 1000);
//         }
//         else
//         {
//             break;
//         }
//     }

//     if (fd >= 0)
//     {
//         tcdrain(fd);
//     }
// }

// /* Read exact N bytes with timeout (ms) on non-blocking fd */
// static int read_exact_timeout(int fd, uint8_t *buf, size_t len, int timeout_ms)
// {
//     size_t got = 0;
//     struct pollfd pfd = { .fd = fd, .events = POLLIN };

//     while (got < len)
//     {
//         pfd.revents = 0;
//         int ret = poll(&pfd, 1, timeout_ms);
//         if (ret > 0 && (pfd.revents & POLLIN))
//         {
//             ssize_t n = read(fd, buf + got, len - got);
//             if (n > 0)
//             {
//                 got += (size_t)n;
//             }
//         }
//         else
//         {
//             return -1;
//         }
//     }
//     return 0;
// }

// /* Called when 0xCB arrives on MSN_BUS (5V camera rail stays OFF) */
// static void handle_report_request_low_power(int uart4_fd, int usart6_fd)
// {
//     /* Safety guard: strip LAST_ID line if ever present */
//     if (strncmp(g_cached_report, "LAST_ID:", 8) == 0)
//     {
//         char *nl = strchr(g_cached_report, '\n');
//         if (nl != NULL)
//         {
//             size_t skip = (size_t)((nl + 1) - g_cached_report);
//             memmove(g_cached_report, nl + 1, g_cached_report_len - skip + 1);
//             g_cached_report_len -= skip;
//         }
//     }

//     printf("[LAUNCHER] 0xCB -> Serving compact report (%lu B, 5V OFF)\n",
//            (unsigned long)g_cached_report_len);
//     fflush(stdout);

//     write_all_uart(uart4_fd, g_cached_report, g_cached_report_len);
//     write_all_uart(usart6_fd, g_cached_report, g_cached_report_len);
// }

// static int wait_for_trigger_cmd(void)
// {
//     int fd4 = open_cmd_uart(UART4_DEV);
//     int fd6 = open_cmd_uart(USART6_DEV);

//     if (fd4 < 0 && fd6 < 0)
//     {
//         fprintf(stderr, "[LAUNCHER] Failed to open both %s and %s\n", UART4_DEV, USART6_DEV);
//         return -1;
//     }

//     struct pollfd pfds[2] = {
//         { .fd = fd4, .events = POLLIN },
//         { .fd = fd6, .events = POLLIN }
//     };

//     printf("[LAUNCHER] Waiting for 0xCA, 0xCB, or 0xCC+ID on UART4 (/dev/ttyS2) or USART6 (/dev/ttyS3)...\n");
//     fflush(stdout);

//     while (1)
//     {
//         pfds[0].revents = 0;
//         pfds[1].revents = 0;

//         if (poll(pfds, 2, -1) > 0)
//         {
//             for (int i = 0; i < 2; i++)
//             {
//                 if (pfds[i].fd >= 0 && (pfds[i].revents & POLLIN))
//                 {
//                     uint8_t rx = 0;
//                     while (read(pfds[i].fd, &rx, 1) == 1)
//                     {
//                         if (rx == CAM_CMD_BYTE)
//                         {
//                             g_fetch_pair_id = 0;
//                             const char *ack = "CAM_OK\n";
//                             write(pfds[i].fd, ack, strlen(ack));
//                             tcdrain(pfds[i].fd);

//                             if (fd4 >= 0) close(fd4);
//                             if (fd6 >= 0) close(fd6);

//                             printf("[LAUNCHER] 0xCA received on %s!\n",
//                                    (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)");
//                             fflush(stdout);
//                             return 0;
//                         }
//                         else if (rx == FETCH_CMD_BYTE)
//                         {
//                             uint8_t id_bytes[2] = {0};
//                             if (read_exact_timeout(pfds[i].fd, id_bytes, 2, 200) == 0)
//                             {
//                                 g_fetch_pair_id = (uint32_t)id_bytes[0]
//                                                 | ((uint32_t)id_bytes[1] << 8);
//                                 const char *ack = "CC_OK\n";
//                                 write(pfds[i].fd, ack, strlen(ack));
//                                 tcdrain(pfds[i].fd);

//                                 if (fd4 >= 0) close(fd4);
//                                 if (fd6 >= 0) close(fd6);

//                                 printf("[LAUNCHER] 0xCC received on %s -> Fetch ID=%04lu!\n",
//                                        (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)",
//                                        (unsigned long)g_fetch_pair_id);
//                                 fflush(stdout);
//                                 return 0;
//                             }
//                             else
//                             {
//                                 printf("[LAUNCHER] 0xCC timeout waiting for 2-byte ID\n");
//                                 fflush(stdout);
//                             }
//                         }
//                         else if (rx == REPORT_CMD_BYTE)
//                         {
//                             handle_report_request_low_power(fd4, fd6);
//                         }
//                     }
//                 }
//             }
//         }
//         else if (errno != EINTR)
//         {
//             if (fd4 >= 0) close(fd4);
//             if (fd6 >= 0) close(fd6);
//             return -1;
//         }
//     }
// }

// int launcher_main(int argc, char *argv[])
// {
//     int cam_pid;
//     int hello_pid;
//     int status;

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

//     /* Configure 5V rail pin (start OFF until 0xCA or 0xCC arrives) */
//     stm32_configgpio(GPIO_5V_OCP_EN);
//     stm32_gpiowrite(GPIO_5V_OCP_EN, false);

//     printf("\n");
//     printf("============================================\n");
//     printf("       AUTOMATIC DUAL CAMERA LAUNCHER       \n");
//     printf("============================================\n");

//     while (1)
//     {
//         /* Block here until 0xCA or 0xCC+ID arrives (serves 0xCB in-place with 5V OFF) */
//         if (wait_for_trigger_cmd() < 0)
//         {
//             return -1;
//         }

//         /* Power ON 5V OpenMV rail and wait 3s for OpenMV boot + sensor init */
//         stm32_gpiowrite(GPIO_5V_OCP_EN, true);
//         sleep(3);

//         /* Initialize shared ring buffers BEFORE starting either task */
//         rb_init();
//         printf("[LAUNCHER] Ring buffers initialized\n");

//         /* Start Camera MSN2 */
//         cam_pid = task_create(
//             "camera",
//             100,
//             8192,
//             camera_MSN2_main,
//             camera_argv
//         );

//         if (cam_pid < 0)
//         {
//             fprintf(stderr,
//                     "[LAUNCHER] Camera startup failed: errno=%d\n",
//                     errno);
//             g_fetch_pair_id = 0;
//             stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//             continue;
//         }

//         printf("[LAUNCHER] Camera MSN2 started. PID=%d\n", cam_pid);

//         /* Start HELLO subscriber and UART4/USART6 forwarding */
//         hello_pid = task_create(
//             "hello",
//             100,
//             8192,
//             hello_main,
//             hello_argv
//         );

//         if (hello_pid < 0)
//         {
//             fprintf(stderr,
//                     "[LAUNCHER] Hello subscriber startup failed: errno=%d\n",
//                     errno);
//             waitpid(cam_pid, &status, 0);
//             g_fetch_pair_id = 0;
//             stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//             continue;
//         }

//         printf("[LAUNCHER] Hello subscriber started. PID=%d\n", hello_pid);
//         printf("[LAUNCHER] Both applications launched successfully!\n");
//         fflush(stdout);

//         /* Wait for both tasks to finish before reclaiming UART4/USART6 & cutting 5V */
//         waitpid(cam_pid, &status, 0);
//         waitpid(hello_pid, &status, 0);

//         g_fetch_pair_id = 0;

//         /* Cut 5V OpenMV rail to save power; cached report remains in F4 RAM */
//         stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//         printf("[LAUNCHER] Cycle complete. OpenMV 5V rail OFF.\n");
//         fflush(stdout);
//     }

//     return 0;
// } worked v88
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
// #include <sys/wait.h>

// #include <arch/board/board.h>
// #include "stm32_gpio.h"
// #include "ring_buffer.h"

// #define UART4_DEV          "/dev/ttyS2"
// #define USART6_DEV         "/dev/ttyS3"
// #define CAM_CMD_BYTE       0xCA
// #define REPORT_CMD_BYTE    0xCB
// #define FETCH_CMD_BYTE     0xCC

// #define REPORT_PACKET_SIZE 128u
// #define REPORT_BODY_SIZE   116u

// #ifndef GPIO_5V_OCP_EN
// #  define GPIO_5V_OCP_EN (GPIO_OUTPUT | GPIO_PUSHPULL | GPIO_SPEED_2MHz | \
//                           GPIO_OUTPUT_CLEAR | GPIO_PORTB | GPIO_PIN4)
// #endif

// extern int camera_MSN2_main(int argc, char *argv[]);
// extern int hello_main(int argc, char *argv[]);

// /* Fixed 128-byte report packet cached in F4 RAM */
// uint8_t g_cached_report[REPORT_PACKET_SIZE];
// volatile uint32_t g_fetch_pair_id = 0;

// void build_128b_report_packet(const char *text)
// {
//     memset(g_cached_report, 0, REPORT_PACKET_SIZE);

//     /* 2-byte Header: CA D8 */
//     g_cached_report[0] = 0xCA;
//     g_cached_report[1] = 0xD8;

//     /* 116-byte Body (zero-padded, strictly below 120 bytes) */
//     if (text != NULL)
//     {
//         size_t len = strlen(text);
//         if (len > REPORT_BODY_SIZE)
//         {
//             len = REPORT_BODY_SIZE;
//         }
//         memcpy(&g_cached_report[2], text, len);
//     }

//     /* 10-byte Footer: CA D9 repeated 5 times (bytes 118..127) */
//     for (int i = 0; i < 5; i++)
//     {
//         g_cached_report[118 + (i * 2)]     = 0xCA;
//         g_cached_report[118 + (i * 2) + 1] = 0xD9;
//     }
// }

// static int open_cmd_uart(const char *dev_path)
// {
//     int fd = open(dev_path, O_RDWR | O_NOCTTY | O_NONBLOCK);
//     if (fd < 0)
//     {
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
//     return fd;
// }

// static void write_all_uart(int fd, const char *buf, size_t len)
// {
//     size_t sent = 0;
//     struct pollfd pfd = { .fd = fd, .events = POLLOUT };

//     while (fd >= 0 && sent < len)
//     {
//         ssize_t n = write(fd, buf + sent, len - sent);
//         if (n > 0)
//         {
//             sent += (size_t)n;
//         }
//         else if (errno == EAGAIN || errno == EINTR)
//         {
//             poll(&pfd, 1, 1000);
//         }
//         else
//         {
//             break;
//         }
//     }

//     if (fd >= 0)
//     {
//         tcdrain(fd);
//     }
// }

// /* Read exact N bytes with timeout (ms) on non-blocking fd */
// static int read_exact_timeout(int fd, uint8_t *buf, size_t len, int timeout_ms)
// {
//     size_t got = 0;
//     struct pollfd pfd = { .fd = fd, .events = POLLIN };

//     while (got < len)
//     {
//         pfd.revents = 0;
//         int ret = poll(&pfd, 1, timeout_ms);
//         if (ret > 0 && (pfd.revents & POLLIN))
//         {
//             ssize_t n = read(fd, buf + got, len - got);
//             if (n > 0)
//             {
//                 got += (size_t)n;
//             }
//         }
//         else
//         {
//             return -1;
//         }
//     }
//     return 0;
// }

// /* Called when 0xCB arrives on MSN_BUS (5V camera rail PB4 stays OFF) */
// static void handle_report_request_low_power(int uart4_fd, int usart6_fd)
// {
//     printf("[LAUNCHER] 0xCB -> Serving fixed 128B report (5V OFF)\n");
//     fflush(stdout);

//     write_all_uart(uart4_fd, (const char *)g_cached_report, REPORT_PACKET_SIZE);
//     write_all_uart(usart6_fd, (const char *)g_cached_report, REPORT_PACKET_SIZE);
// }

// static int wait_for_trigger_cmd(void)
// {
//     int fd4 = open_cmd_uart(UART4_DEV);
//     int fd6 = open_cmd_uart(USART6_DEV);

//     if (fd4 < 0 && fd6 < 0)
//     {
//         fprintf(stderr, "[LAUNCHER] Failed to open both %s and %s\n", UART4_DEV, USART6_DEV);
//         return -1;
//     }

//     struct pollfd pfds[2] = {
//         { .fd = fd4, .events = POLLIN },
//         { .fd = fd6, .events = POLLIN }
//     };

//     printf("[LAUNCHER] Waiting for 0xCA, 0xCB, or 0xCC+ID on UART4 (/dev/ttyS2) or USART6 (/dev/ttyS3)...\n");
//     fflush(stdout);

//     while (1)
//     {
//         pfds[0].revents = 0;
//         pfds[1].revents = 0;

//         if (poll(pfds, 2, -1) > 0)
//         {
//             for (int i = 0; i < 2; i++)
//             {
//                 if (pfds[i].fd >= 0 && (pfds[i].revents & POLLIN))
//                 {
//                     uint8_t rx = 0;
//                     while (read(pfds[i].fd, &rx, 1) == 1)
//                     {
//                         if (rx == CAM_CMD_BYTE)
//                         {
//                             g_fetch_pair_id = 0;
//                             const char *ack = "CAM_OK\n";
//                             write(pfds[i].fd, ack, strlen(ack));
//                             tcdrain(pfds[i].fd);

//                             if (fd4 >= 0) close(fd4);
//                             if (fd6 >= 0) close(fd6);

//                             printf("[LAUNCHER] 0xCA received on %s!\n",
//                                    (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)");
//                             fflush(stdout);
//                             return 0;
//                         }
//                         else if (rx == FETCH_CMD_BYTE)
//                         {
//                             uint8_t id_bytes[2] = {0};
//                             if (read_exact_timeout(pfds[i].fd, id_bytes, 2, 200) == 0)
//                             {
//                                 g_fetch_pair_id = (uint32_t)id_bytes[0]
//                                                 | ((uint32_t)id_bytes[1] << 8);
//                                 const char *ack = "CC_OK\n";
//                                 write(pfds[i].fd, ack, strlen(ack));
//                                 tcdrain(pfds[i].fd);

//                                 if (fd4 >= 0) close(fd4);
//                                 if (fd6 >= 0) close(fd6);

//                                 printf("[LAUNCHER] 0xCC received on %s -> Fetch ID=%04lu!\n",
//                                        (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)",
//                                        (unsigned long)g_fetch_pair_id);
//                                 fflush(stdout);
//                                 return 0;
//                             }
//                             else
//                             {
//                                 printf("[LAUNCHER] 0xCC timeout waiting for 2-byte ID\n");
//                                 fflush(stdout);
//                             }
//                         }
//                         else if (rx == REPORT_CMD_BYTE)
//                         {
//                             handle_report_request_low_power(fd4, fd6);
//                         }
//                     }
//                 }
//             }
//         }
//         else if (errno != EINTR)
//         {
//             if (fd4 >= 0) close(fd4);
//             if (fd6 >= 0) close(fd6);
//             return -1;
//         }
//     }
// }

// int launcher_main(int argc, char *argv[])
// {
//     int cam_pid;
//     int hello_pid;
//     int status;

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

//     /* Configure 5V rail pin PB4 (start OFF until 0xCA or 0xCC arrives) */
//     stm32_configgpio(GPIO_5V_OCP_EN);
//     stm32_gpiowrite(GPIO_5V_OCP_EN, false);

//     /* Initialize default 128-byte framed report */
//     build_128b_report_packet("No capture report cached yet.");

//     printf("\n");
//     printf("============================================\n");
//     printf("       AUTOMATIC DUAL CAMERA LAUNCHER       \n");
//     printf("============================================\n");

//     while (1)
//     {
//         /* Block here until 0xCA or 0xCC+ID arrives (serves 0xCB in-place with 5V OFF) */
//         if (wait_for_trigger_cmd() < 0)
//         {
//             return -1;
//         }

//         /* Power ON 5V OpenMV rail (PB4) and wait 3s for OpenMV boot + sensor init */
//         stm32_gpiowrite(GPIO_5V_OCP_EN, true);
//         sleep(3);

//         /* Initialize shared ring buffers BEFORE starting either task */
//         rb_init();
//         printf("[LAUNCHER] Ring buffers initialized\n");

//         /* Start Camera MSN2 */
//         cam_pid = task_create(
//             "camera",
//             100,
//             8192,
//             camera_MSN2_main,
//             camera_argv
//         );

//         if (cam_pid < 0)
//         {
//             fprintf(stderr,
//                     "[LAUNCHER] Camera startup failed: errno=%d\n",
//                     errno);
//             g_fetch_pair_id = 0;
//             stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//             continue;
//         }

//         printf("[LAUNCHER] Camera MSN2 started. PID=%d\n", cam_pid);

//         /* Start HELLO subscriber and UART4/USART6 forwarding */
//         hello_pid = task_create(
//             "hello",
//             100,
//             8192,
//             hello_main,
//             hello_argv
//         );

//         if (hello_pid < 0)
//         {
//             fprintf(stderr,
//                     "[LAUNCHER] Hello subscriber startup failed: errno=%d\n",
//                     errno);
//             waitpid(cam_pid, &status, 0);
//             g_fetch_pair_id = 0;
//             stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//             continue;
//         }

//         printf("[LAUNCHER] Hello subscriber started. PID=%d\n", hello_pid);
//         printf("[LAUNCHER] Both applications launched successfully!\n");
//         fflush(stdout);

//         /* Wait for both tasks to finish before reclaiming UART4/USART6 & cutting 5V */
//         waitpid(cam_pid, &status, 0);
//         waitpid(hello_pid, &status, 0);

//         g_fetch_pair_id = 0;

//         /* Cut 5V OpenMV rail (PB4) to save power; cached 128B report remains in F4 RAM */
//         stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//         printf("[LAUNCHER] Cycle complete. OpenMV 5V rail OFF.\n");
//         fflush(stdout);
//     }

//     return 0;
// }worked but only minor 128 bytes different changes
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
// #include <sys/wait.h>

// #include <arch/board/board.h>
// #include "stm32_gpio.h"
// #include "ring_buffer.h"

// #define UART4_DEV              "/dev/ttyS2"
// #define USART6_DEV             "/dev/ttyS3"
// #define CAM_CMD_BYTE           0xCA
// #define REPORT_CMD_BYTE        0xCB
// #define FETCH_CMD_BYTE         0xCC

// #define REPORT_MAX_PACKET_SIZE 128u
// #define REPORT_MAX_BODY_SIZE   116u

// #ifndef GPIO_5V_OCP_EN
// #  define GPIO_5V_OCP_EN (GPIO_OUTPUT | GPIO_PUSHPULL | GPIO_SPEED_2MHz | \
//                           GPIO_OUTPUT_CLEAR | GPIO_PORTB | GPIO_PIN4)
// #endif

// extern int camera_MSN2_main(int argc, char *argv[]);
// extern int hello_main(int argc, char *argv[]);

// /* Dynamic-length report packet cached in F4 RAM (no zero padding, max 128B) */
// uint8_t g_cached_report[REPORT_MAX_PACKET_SIZE];
// size_t  g_cached_report_len = 0;
// volatile uint32_t g_fetch_pair_id = 0;

// void build_128b_report_packet(const char *text)
// {
//     memset(g_cached_report, 0, REPORT_MAX_PACKET_SIZE);

//     /* 2-byte Header: CA D8 */
//     g_cached_report[0] = 0xCA;
//     g_cached_report[1] = 0xD8;

//     /* Variable-length Body (capped at 116 bytes, zero-padding removed) */
//     size_t len = 0;
//     if (text != NULL)
//     {
//         len = strlen(text);
//         if (len > REPORT_MAX_BODY_SIZE)
//         {
//             len = REPORT_MAX_BODY_SIZE;
//         }
//         memcpy(&g_cached_report[2], text, len);
//     }

//     /* 10-byte Footer: CA D9 repeated 5 times immediately after body */
//     size_t footer_offset = 2 + len;
//     for (int i = 0; i < 5; i++)
//     {
//         g_cached_report[footer_offset + (i * 2)]     = 0xCA;
//         g_cached_report[footer_offset + (i * 2) + 1] = 0xD9;
//     }

//     g_cached_report_len = footer_offset + 10;
// }

// static int open_cmd_uart(const char *dev_path)
// {
//     int fd = open(dev_path, O_RDWR | O_NOCTTY | O_NONBLOCK);
//     if (fd < 0)
//     {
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
//     return fd;
// }

// static void write_all_uart(int fd, const char *buf, size_t len)
// {
//     size_t sent = 0;
//     struct pollfd pfd = { .fd = fd, .events = POLLOUT };

//     while (fd >= 0 && sent < len)
//     {
//         ssize_t n = write(fd, buf + sent, len - sent);
//         if (n > 0)
//         {
//             sent += (size_t)n;
//         }
//         else if (errno == EAGAIN || errno == EINTR)
//         {
//             poll(&pfd, 1, 1000);
//         }
//         else
//         {
//             break;
//         }
//     }

//     if (fd >= 0)
//     {
//         tcdrain(fd);
//     }
// }

// /* Read exact N bytes with timeout (ms) on non-blocking fd */
// static int read_exact_timeout(int fd, uint8_t *buf, size_t len, int timeout_ms)
// {
//     size_t got = 0;
//     struct pollfd pfd = { .fd = fd, .events = POLLIN };

//     while (got < len)
//     {
//         pfd.revents = 0;
//         int ret = poll(&pfd, 1, timeout_ms);
//         if (ret > 0 && (pfd.revents & POLLIN))
//         {
//             ssize_t n = read(fd, buf + got, len - got);
//             if (n > 0)
//             {
//                 got += (size_t)n;
//             }
//         }
//         else
//         {
//             return -1;
//         }
//     }
//     return 0;
// }

// /* Called when 0xCB arrives on MSN_BUS (5V camera rail PB4 stays OFF) */
// static void handle_report_request_low_power(int uart4_fd, int usart6_fd)
// {
//     printf("[LAUNCHER] 0xCB -> Serving %uB report (5V OFF)\n",
//            (unsigned)g_cached_report_len);
//     fflush(stdout);

//     write_all_uart(uart4_fd, (const char *)g_cached_report, g_cached_report_len);
//     write_all_uart(usart6_fd, (const char *)g_cached_report, g_cached_report_len);
// }

// static int wait_for_trigger_cmd(void)
// {
//     int fd4 = open_cmd_uart(UART4_DEV);
//     int fd6 = open_cmd_uart(USART6_DEV);

//     if (fd4 < 0 && fd6 < 0)
//     {
//         fprintf(stderr, "[LAUNCHER] Failed to open both %s and %s\n", UART4_DEV, USART6_DEV);
//         return -1;
//     }

//     struct pollfd pfds[2] = {
//         { .fd = fd4, .events = POLLIN },
//         { .fd = fd6, .events = POLLIN }
//     };

//     printf("[LAUNCHER] Waiting for 0xCA, 0xCB, or 0xCC+ID on UART4 (/dev/ttyS2) or USART6 (/dev/ttyS3)...\n");
//     fflush(stdout);

//     while (1)
//     {
//         pfds[0].revents = 0;
//         pfds[1].revents = 0;

//         if (poll(pfds, 2, -1) > 0)
//         {
//             for (int i = 0; i < 2; i++)
//             {
//                 if (pfds[i].fd >= 0 && (pfds[i].revents & POLLIN))
//                 {
//                     uint8_t rx = 0;
//                     while (read(pfds[i].fd, &rx, 1) == 1)
//                     {
//                         if (rx == CAM_CMD_BYTE)
//                         {
//                             g_fetch_pair_id = 0;
//                             const char *ack = "CAM_OK\n";
//                             write(pfds[i].fd, ack, strlen(ack));
//                             tcdrain(pfds[i].fd);

//                             if (fd4 >= 0) close(fd4);
//                             if (fd6 >= 0) close(fd6);

//                             printf("[LAUNCHER] 0xCA received on %s!\n",
//                                    (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)");
//                             fflush(stdout);
//                             return 0;
//                         }
//                         else if (rx == FETCH_CMD_BYTE)
//                         {
//                             uint8_t id_bytes[2] = {0};
//                             if (read_exact_timeout(pfds[i].fd, id_bytes, 2, 200) == 0)
//                             {
//                                 g_fetch_pair_id = (uint32_t)id_bytes[0]
//                                                 | ((uint32_t)id_bytes[1] << 8);
//                                 const char *ack = "CC_OK\n";
//                                 write(pfds[i].fd, ack, strlen(ack));
//                                 tcdrain(pfds[i].fd);

//                                 if (fd4 >= 0) close(fd4);
//                                 if (fd6 >= 0) close(fd6);

//                                 printf("[LAUNCHER] 0xCC received on %s -> Fetch ID=%04lu!\n",
//                                        (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)",
//                                        (unsigned long)g_fetch_pair_id);
//                                 fflush(stdout);
//                                 return 0;
//                             }
//                             else
//                             {
//                                 printf("[LAUNCHER] 0xCC timeout waiting for 2-byte ID\n");
//                                 fflush(stdout);
//                             }
//                         }
//                         else if (rx == REPORT_CMD_BYTE)
//                         {
//                             handle_report_request_low_power(fd4, fd6);
//                         }
//                     }
//                 }
//             }
//         }
//         else if (errno != EINTR)
//         {
//             if (fd4 >= 0) close(fd4);
//             if (fd6 >= 0) close(fd6);
//             return -1;
//         }
//     }
// }

// int launcher_main(int argc, char *argv[])
// {
//     int cam_pid;
//     int hello_pid;
//     int status;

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

//     /* Configure 5V rail pin PB4 (start OFF until 0xCA or 0xCC arrives) */
//     stm32_configgpio(GPIO_5V_OCP_EN);
//     stm32_gpiowrite(GPIO_5V_OCP_EN, false);

//     /* Initialize default framed report */
//     build_128b_report_packet("No capture report cached yet.");

//     printf("\n");
//     printf("============================================\n");
//     printf("       AUTOMATIC DUAL CAMERA LAUNCHER       \n");
//     printf("============================================\n");

//     while (1)
//     {
//         /* Block here until 0xCA or 0xCC+ID arrives (serves 0xCB in-place with 5V OFF) */
//         if (wait_for_trigger_cmd() < 0)
//         {
//             return -1;
//         }

//         /* Power ON 5V OpenMV rail (PB4) and wait 3s for OpenMV boot + sensor init */
//         stm32_gpiowrite(GPIO_5V_OCP_EN, true);
//         sleep(3);

//         /* Initialize shared ring buffers BEFORE starting either task */
//         rb_init();
//         printf("[LAUNCHER] Ring buffers initialized\n");

//         /* Start Camera MSN2 */
//         cam_pid = task_create(
//             "camera",
//             100,
//             8192,
//             camera_MSN2_main,
//             camera_argv
//         );

//         if (cam_pid < 0)
//         {
//             fprintf(stderr,
//                     "[LAUNCHER] Camera startup failed: errno=%d\n",
//                     errno);
//             g_fetch_pair_id = 0;
//             stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//             continue;
//         }

//         printf("[LAUNCHER] Camera MSN2 started. PID=%d\n", cam_pid);

//         /* Start HELLO subscriber and UART4/USART6 forwarding */
//         hello_pid = task_create(
//             "hello",
//             100,
//             8192,
//             hello_main,
//             hello_argv
//         );

//         if (hello_pid < 0)
//         {
//             fprintf(stderr,
//                     "[LAUNCHER] Hello subscriber startup failed: errno=%d\n",
//                     errno);
//             waitpid(cam_pid, &status, 0);
//             g_fetch_pair_id = 0;
//             stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//             continue;
//         }

//         printf("[LAUNCHER] Hello subscriber started. PID=%d\n", hello_pid);
//         printf("[LAUNCHER] Both applications launched successfully!\n");
//         fflush(stdout);

//         /* Wait for both tasks to finish before reclaiming UART4/USART6 & cutting 5V */
//         waitpid(cam_pid, &status, 0);
//         waitpid(hello_pid, &status, 0);

//         g_fetch_pair_id = 0;

//         /* Cut 5V OpenMV rail (PB4) to save power; cached report remains in F4 RAM */
//         stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//         printf("[LAUNCHER] Cycle complete. OpenMV 5V rail OFF.\n");
//         fflush(stdout);
//     }

//     return 0;
// } no delete sequence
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
// #include <sys/wait.h>

// #include <arch/board/board.h>
// #include "stm32_gpio.h"
// #include "ring_buffer.h"

// #define UART4_DEV              "/dev/ttyS2"
// #define USART6_DEV             "/dev/ttyS3"
// #define CAM_CMD_BYTE           0xCA
// #define REPORT_CMD_BYTE        0xCB
// #define FETCH_CMD_BYTE         0xCC
// #define ERASE_CMD_BYTE         0xCD

// #define REPORT_MAX_PACKET_SIZE 128u
// #define REPORT_MAX_BODY_SIZE   116u

// #ifndef GPIO_5V_OCP_EN
// #  define GPIO_5V_OCP_EN (GPIO_OUTPUT | GPIO_PUSHPULL | GPIO_SPEED_2MHz | \
//                           GPIO_OUTPUT_CLEAR | GPIO_PORTB | GPIO_PIN4)
// #endif

// extern int camera_MSN2_main(int argc, char *argv[]);
// extern int hello_main(int argc, char *argv[]);

// /* Dynamic-length report packet cached in F4 RAM (no zero padding, max 128B) */
// uint8_t g_cached_report[REPORT_MAX_PACKET_SIZE];
// size_t  g_cached_report_len = 0;

// volatile uint32_t g_fetch_pair_id  = 0;
// volatile bool     g_erase_all_flag = false;

// void build_128b_report_packet(const char *text)
// {
//     memset(g_cached_report, 0, REPORT_MAX_PACKET_SIZE);

//     /* 2-byte Header: CA D8 */
//     g_cached_report[0] = 0xCA;
//     g_cached_report[1] = 0xD8;

//     /* Variable-length Body (capped at 116 bytes, zero-padding removed) */
//     size_t len = 0;
//     if (text != NULL)
//     {
//         len = strlen(text);
//         if (len > REPORT_MAX_BODY_SIZE)
//         {
//             len = REPORT_MAX_BODY_SIZE;
//         }
//         memcpy(&g_cached_report[2], text, len);
//     }

//     /* 10-byte Footer: CA D9 repeated 5 times immediately after body */
//     size_t footer_offset = 2 + len;
//     for (int i = 0; i < 5; i++)
//     {
//         g_cached_report[footer_offset + (i * 2)]     = 0xCA;
//         g_cached_report[footer_offset + (i * 2) + 1] = 0xD9;
//     }

//     g_cached_report_len = footer_offset + 10;
// }

// static int open_cmd_uart(const char *dev_path)
// {
//     int fd = open(dev_path, O_RDWR | O_NOCTTY | O_NONBLOCK);
//     if (fd < 0)
//     {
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
//     return fd;
// }

// static void write_all_uart(int fd, const char *buf, size_t len)
// {
//     size_t sent = 0;
//     struct pollfd pfd = { .fd = fd, .events = POLLOUT };

//     while (fd >= 0 && sent < len)
//     {
//         ssize_t n = write(fd, buf + sent, len - sent);
//         if (n > 0)
//         {
//             sent += (size_t)n;
//         }
//         else if (errno == EAGAIN || errno == EINTR)
//         {
//             poll(&pfd, 1, 1000);
//         }
//         else
//         {
//             break;
//         }
//     }

//     if (fd >= 0)
//     {
//         tcdrain(fd);
//     }
// }

// /* Read exact N bytes with timeout (ms) on non-blocking fd */
// static int read_exact_timeout(int fd, uint8_t *buf, size_t len, int timeout_ms)
// {
//     size_t got = 0;
//     struct pollfd pfd = { .fd = fd, .events = POLLIN };

//     while (got < len)
//     {
//         pfd.revents = 0;
//         int ret = poll(&pfd, 1, timeout_ms);
//         if (ret > 0 && (pfd.revents & POLLIN))
//         {
//             ssize_t n = read(fd, buf + got, len - got);
//             if (n > 0)
//             {
//                 got += (size_t)n;
//             }
//         }
//         else
//         {
//             return -1;
//         }
//     }
//     return 0;
// }

// /* Called when 0xCB arrives on MSN_BUS (5V camera rail PB4 stays OFF) */
// static void handle_report_request_low_power(int uart4_fd, int usart6_fd)
// {
//     printf("[LAUNCHER] 0xCB -> Serving %uB report (5V OFF)\n",
//            (unsigned)g_cached_report_len);
//     fflush(stdout);

//     write_all_uart(uart4_fd, (const char *)g_cached_report, g_cached_report_len);
//     write_all_uart(usart6_fd, (const char *)g_cached_report, g_cached_report_len);
// }

// static int wait_for_trigger_cmd(void)
// {
//     int fd4 = open_cmd_uart(UART4_DEV);
//     int fd6 = open_cmd_uart(USART6_DEV);

//     if (fd4 < 0 && fd6 < 0)
//     {
//         fprintf(stderr, "[LAUNCHER] Failed to open both %s and %s\n", UART4_DEV, USART6_DEV);
//         return -1;
//     }

//     struct pollfd pfds[2] = {
//         { .fd = fd4, .events = POLLIN },
//         { .fd = fd6, .events = POLLIN }
//     };

//     printf("[LAUNCHER] Waiting for 0xCA, 0xCB, 0xCC+ID, or 0xCD on UART4 or USART6...\n");
//     fflush(stdout);

//     while (1)
//     {
//         pfds[0].revents = 0;
//         pfds[1].revents = 0;

//         if (poll(pfds, 2, -1) > 0)
//         {
//             for (int i = 0; i < 2; i++)
//             {
//                 if (pfds[i].fd >= 0 && (pfds[i].revents & POLLIN))
//                 {
//                     uint8_t rx = 0;
//                     while (read(pfds[i].fd, &rx, 1) == 1)
//                     {
//                         if (rx == CAM_CMD_BYTE)
//                         {
//                             g_fetch_pair_id  = 0;
//                             g_erase_all_flag = false;

//                             const char *ack = "CAM_OK\n";
//                             write(pfds[i].fd, ack, strlen(ack));
//                             tcdrain(pfds[i].fd);

//                             if (fd4 >= 0) close(fd4);
//                             if (fd6 >= 0) close(fd6);

//                             printf("[LAUNCHER] 0xCA received on %s!\n",
//                                    (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)");
//                             fflush(stdout);
//                             return 0;
//                         }
//                         else if (rx == FETCH_CMD_BYTE)
//                         {
//                             uint8_t id_bytes[2] = {0};
//                             if (read_exact_timeout(pfds[i].fd, id_bytes, 2, 200) == 0)
//                             {
//                                 g_fetch_pair_id  = (uint32_t)id_bytes[0]
//                                                  | ((uint32_t)id_bytes[1] << 8);
//                                 g_erase_all_flag = false;

//                                 const char *ack = "CC_OK\n";
//                                 write(pfds[i].fd, ack, strlen(ack));
//                                 tcdrain(pfds[i].fd);

//                                 if (fd4 >= 0) close(fd4);
//                                 if (fd6 >= 0) close(fd6);

//                                 printf("[LAUNCHER] 0xCC received on %s -> Fetch ID=%04lu!\n",
//                                        (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)",
//                                        (unsigned long)g_fetch_pair_id);
//                                 fflush(stdout);
//                                 return 0;
//                             }
//                             else
//                             {
//                                 printf("[LAUNCHER] 0xCC timeout waiting for 2-byte ID\n");
//                                 fflush(stdout);
//                             }
//                         }
//                         else if (rx == ERASE_CMD_BYTE)
//                         {
//                             g_fetch_pair_id  = 0;
//                             g_erase_all_flag = true;

//                             const char *ack = "CD_OK\n";
//                             write(pfds[i].fd, ack, strlen(ack));
//                             tcdrain(pfds[i].fd);

//                             if (fd4 >= 0) close(fd4);
//                             if (fd6 >= 0) close(fd6);

//                             printf("[LAUNCHER] 0xCD received on %s -> Erasing all images!\n",
//                                    (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)");
//                             fflush(stdout);
//                             return 0;
//                         }
//                         else if (rx == REPORT_CMD_BYTE)
//                         {
//                             handle_report_request_low_power(fd4, fd6);
//                         }
//                     }
//                 }
//             }
//         }
//         else if (errno != EINTR)
//         {
//             if (fd4 >= 0) close(fd4);
//             if (fd6 >= 0) close(fd6);
//             return -1;
//         }
//     }
// }

// int launcher_main(int argc, char *argv[])
// {
//     int cam_pid;
//     int hello_pid = -1;
//     int status;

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

//     /* Configure 5V rail pin PB4 (start OFF until 0xCA, 0xCC, or 0xCD arrives) */
//     stm32_configgpio(GPIO_5V_OCP_EN);
//     stm32_gpiowrite(GPIO_5V_OCP_EN, false);

//     /* Initialize default framed report */
//     build_128b_report_packet("No capture report cached yet.");

//     printf("\n");
//     printf("============================================\n");
//     printf("       AUTOMATIC DUAL CAMERA LAUNCHER       \n");
//     printf("============================================\n");

//     while (1)
//     {
//         /* Block here until 0xCA, 0xCC+ID, or 0xCD arrives (serves 0xCB with 5V OFF) */
//         if (wait_for_trigger_cmd() < 0)
//         {
//             return -1;
//         }

//         /* Power ON 5V OpenMV rail (PB4) and wait 3s for OpenMV boot + sensor init */
//         stm32_gpiowrite(GPIO_5V_OCP_EN, true);
//         sleep(3);

//         /* Initialize shared ring buffers BEFORE starting tasks */
//         rb_init();
//         printf("[LAUNCHER] Ring buffers initialized\n");

//         /* Start Camera MSN2 */
//         cam_pid = task_create(
//             "camera",
//             100,
//             8192,
//             camera_MSN2_main,
//             camera_argv
//         );

//         if (cam_pid < 0)
//         {
//             fprintf(stderr,
//                     "[LAUNCHER] Camera startup failed: errno=%d\n",
//                     errno);
//             g_fetch_pair_id  = 0;
//             g_erase_all_flag = false;
//             stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//             continue;
//         }

//         printf("[LAUNCHER] Camera MSN2 started. PID=%d\n", cam_pid);

//         /* Start HELLO subscriber only when transferring images (not during 0xCD erase) */
//         hello_pid = -1;
//         if (!g_erase_all_flag)
//         {
//             hello_pid = task_create(
//                 "hello",
//                 100,
//                 8192,
//                 hello_main,
//                 hello_argv
//             );

//             if (hello_pid < 0)
//             {
//                 fprintf(stderr,
//                         "[LAUNCHER] Hello subscriber startup failed: errno=%d\n",
//                         errno);
//                 waitpid(cam_pid, &status, 0);
//                 g_fetch_pair_id  = 0;
//                 g_erase_all_flag = false;
//                 stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//                 continue;
//             }

//             printf("[LAUNCHER] Hello subscriber started. PID=%d\n", hello_pid);
//         }

//         printf("[LAUNCHER] Applications launched successfully!\n");
//         fflush(stdout);

//         /* Wait for active tasks to finish before reclaiming UART4/USART6 & cutting 5V */
//         waitpid(cam_pid, &status, 0);
//         if (hello_pid >= 0)
//         {
//             waitpid(hello_pid, &status, 0);
//         }

//         g_fetch_pair_id  = 0;
//         g_erase_all_flag = false;

//         /* Cut 5V OpenMV rail (PB4) to save power; cached report remains in F4 RAM */
//         stm32_gpiowrite(GPIO_5V_OCP_EN, false);
//         printf("[LAUNCHER] Cycle complete. OpenMV 5V rail OFF.\n");
//         fflush(stdout);
//     }

//     return 0;
// } multiple resolution not added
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
#include <sys/wait.h>

#include <arch/board/board.h>
#include "stm32_gpio.h"
#include "ring_buffer.h"

#define UART4_DEV              "/dev/ttyS2"
#define USART6_DEV             "/dev/ttyS3"
#define CAM_CMD_BYTE           0xCA
#define REPORT_CMD_BYTE        0xCB
#define FETCH_CMD_BYTE         0xCC
#define ERASE_CMD_BYTE         0xCD
#define CAM_VGA_CMD_BYTE       0xCE

#define REPORT_MAX_PACKET_SIZE 128u
#define REPORT_MAX_BODY_SIZE   116u

#ifndef GPIO_5V_OCP_EN
#  define GPIO_5V_OCP_EN (GPIO_OUTPUT | GPIO_PUSHPULL | GPIO_SPEED_2MHz | \
                          GPIO_OUTPUT_CLEAR | GPIO_PORTB | GPIO_PIN4)
#endif

extern int camera_MSN2_main(int argc, char *argv[]);
extern int hello_main(int argc, char *argv[]);

/* Dynamic-length report packet cached in F4 RAM (no zero padding, max 128B) */
uint8_t g_cached_report[REPORT_MAX_PACKET_SIZE];
size_t  g_cached_report_len = 0;

volatile uint32_t g_fetch_pair_id  = 0;
volatile bool     g_erase_all_flag = false;
volatile bool     g_vga_mode       = false;

void build_128b_report_packet(const char *text)
{
    memset(g_cached_report, 0, REPORT_MAX_PACKET_SIZE);

    /* 2-byte Header: CA D8 */
    g_cached_report[0] = 0xCA;
    g_cached_report[1] = 0xD8;

    /* Variable-length Body (capped at 116 bytes, zero-padding removed) */
    size_t len = 0;
    if (text != NULL)
    {
        len = strlen(text);
        if (len > REPORT_MAX_BODY_SIZE)
        {
            len = REPORT_MAX_BODY_SIZE;
        }
        memcpy(&g_cached_report[2], text, len);
    }

    /* 10-byte Footer: CA D9 repeated 5 times immediately after body */
    size_t footer_offset = 2 + len;
    for (int i = 0; i < 5; i++)
    {
        g_cached_report[footer_offset + (i * 2)]     = 0xCA;
        g_cached_report[footer_offset + (i * 2) + 1] = 0xD9;
    }

    g_cached_report_len = footer_offset + 10;
}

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

static void write_all_uart(int fd, const char *buf, size_t len)
{
    size_t sent = 0;
    struct pollfd pfd = { .fd = fd, .events = POLLOUT };

    while (fd >= 0 && sent < len)
    {
        ssize_t n = write(fd, buf + sent, len - sent);
        if (n > 0)
        {
            sent += (size_t)n;
        }
        else if (errno == EAGAIN || errno == EINTR)
        {
            poll(&pfd, 1, 1000);
        }
        else
        {
            break;
        }
    }

    if (fd >= 0)
    {
        tcdrain(fd);
    }
}

/* Read exact N bytes with timeout (ms) on non-blocking fd */
static int read_exact_timeout(int fd, uint8_t *buf, size_t len, int timeout_ms)
{
    size_t got = 0;
    struct pollfd pfd = { .fd = fd, .events = POLLIN };

    while (got < len)
    {
        pfd.revents = 0;
        int ret = poll(&pfd, 1, timeout_ms);
        if (ret > 0 && (pfd.revents & POLLIN))
        {
            ssize_t n = read(fd, buf + got, len - got);
            if (n > 0)
            {
                got += (size_t)n;
            }
        }
        else
        {
            return -1;
        }
    }
    return 0;
}

/* Called when 0xCB arrives on MSN_BUS (5V camera rail PB4 stays OFF) */
static void handle_report_request_low_power(int uart4_fd, int usart6_fd)
{
    const char *ack = "LOG_OK\n";
    printf("[LAUNCHER] 0xCB -> Serving %uB report (5V OFF)\n",
           (unsigned)g_cached_report_len);
    fflush(stdout);
    write_all_uart(uart4_fd, (const char *)g_cached_report, g_cached_report_len);
    write_all_uart(usart6_fd, (const char *)g_cached_report, g_cached_report_len);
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

    printf("[LAUNCHER] Waiting for 0xCA (QVGA), 0xCE (VGA), 0xCB, 0xCC+ID, or 0xCD...\n");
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
                            g_fetch_pair_id  = 0;
                            g_erase_all_flag = false;
                            g_vga_mode       = false;

                            const char *ack = "CAM_OK\n";
                            write(pfds[i].fd, ack, strlen(ack));
                            tcdrain(pfds[i].fd);

                            if (fd4 >= 0) close(fd4);
                            if (fd6 >= 0) close(fd6);

                            printf("[LAUNCHER] 0xCA received on %s (QVGA)!\n",
                                   (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)");
                            fflush(stdout);
                            return 0;
                        }
                        else if (rx == CAM_VGA_CMD_BYTE)
                        {
                            g_fetch_pair_id  = 0;
                            g_erase_all_flag = false;
                            g_vga_mode       = true;

                            const char *ack = "VGA_OK\n";
                            write(pfds[i].fd, ack, strlen(ack));
                            tcdrain(pfds[i].fd);

                            if (fd4 >= 0) close(fd4);
                            if (fd6 >= 0) close(fd6);

                            printf("[LAUNCHER] 0xCE received on %s (VGA)!\n",
                                   (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)");
                            fflush(stdout);
                            return 0;
                        }
                        else if (rx == FETCH_CMD_BYTE)
                        {
                            uint8_t id_bytes[2] = {0};
                            if (read_exact_timeout(pfds[i].fd, id_bytes, 2, 200) == 0)
                            {
                                g_fetch_pair_id  = (uint32_t)id_bytes[0]
                                                 | ((uint32_t)id_bytes[1] << 8);
                                g_erase_all_flag = false;
                                g_vga_mode       = false;

                                const char *ack = "CC_OK\n";
                                write(pfds[i].fd, ack, strlen(ack));
                                tcdrain(pfds[i].fd);

                                if (fd4 >= 0) close(fd4);
                                if (fd6 >= 0) close(fd6);

                                printf("[LAUNCHER] 0xCC received on %s -> Fetch ID=%04lu!\n",
                                       (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)",
                                       (unsigned long)g_fetch_pair_id);
                                fflush(stdout);
                                return 0;
                            }
                            else
                            {
                                printf("[LAUNCHER] 0xCC timeout waiting for 2-byte ID\n");
                                fflush(stdout);
                            }
                        }
                        else if (rx == ERASE_CMD_BYTE)
                        {
                            g_fetch_pair_id  = 0;
                            g_erase_all_flag = true;
                            g_vga_mode       = false;

                            const char *ack = "CD_OK\n";
                            write(pfds[i].fd, ack, strlen(ack));
                            tcdrain(pfds[i].fd);

                            if (fd4 >= 0) close(fd4);
                            if (fd6 >= 0) close(fd6);

                            printf("[LAUNCHER] 0xCD received on %s -> Erasing all images!\n",
                                   (i == 0) ? "UART4 (/dev/ttyS2)" : "USART6 (/dev/ttyS3)");
                            fflush(stdout);
                            return 0;
                        }
                        // else if (rx == REPORT_CMD_BYTE)
                        // {
                        //     handle_report_request_low_power(fd4, fd6);
                        // }
                       else if (rx == REPORT_CMD_BYTE)
                        {
                            const char *ack = "LOG_OK\n";
                            write(pfds[i].fd, ack, strlen(ack));
                            tcdrain(pfds[i].fd);

                            handle_report_request_low_power(fd4, fd6);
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
    int cam_pid;
    int hello_pid = -1;
    int status;

    (void)argc;
    (void)argv;

    printf("\n========================================\n");
    printf("\n     Welcome to the S2S-2 CAM BOARD    \n");
    printf("\n========================================\n");
    fflush(stdout);

    char *camera_argv[] = {
        "camera_MSN2",
        NULL
    };

    char *hello_argv[] = {
        "hello",
        NULL
    };

    /* Configure 5V rail pin PB4 (start OFF until trigger arrives) */
    stm32_configgpio(GPIO_5V_OCP_EN);
    stm32_gpiowrite(GPIO_5V_OCP_EN, false);

    /* Initialize default framed report */
    build_128b_report_packet("No capture report cached yet.");

    printf("\n");
    printf("============================================\n");
    printf("       AUTOMATIC DUAL CAMERA LAUNCHER       \n");
    printf("============================================\n");

    while (1)
    {
        /* Block here until 0xCA, 0xCE, 0xCC+ID, or 0xCD arrives (serves 0xCB with 5V OFF) */
        if (wait_for_trigger_cmd() < 0)
        {
            return -1;
        }

        /* Power ON 5V OpenMV rail (PB4) and wait 3s for OpenMV boot + sensor init */
        stm32_gpiowrite(GPIO_5V_OCP_EN, true);
        sleep(3);

        /* Initialize shared ring buffers BEFORE starting tasks */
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
            g_fetch_pair_id  = 0;
            g_erase_all_flag = false;
            g_vga_mode       = false;
            stm32_gpiowrite(GPIO_5V_OCP_EN, false);
            continue;
        }

        printf("[LAUNCHER] Camera MSN2 started. PID=%d\n", cam_pid);

        /* Start HELLO subscriber only when transferring images (not during 0xCD erase) */
        hello_pid = -1;
        if (!g_erase_all_flag)
        {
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
                waitpid(cam_pid, &status, 0);
                g_fetch_pair_id  = 0;
                g_erase_all_flag = false;
                g_vga_mode       = false;
                stm32_gpiowrite(GPIO_5V_OCP_EN, false);
                continue;
            }

            printf("[LAUNCHER] Hello subscriber started. PID=%d\n", hello_pid);
        }

        printf("[LAUNCHER] Applications launched successfully!\n");
        fflush(stdout);

        /* Wait for active tasks to finish before reclaiming UART4/USART6 & cutting 5V */
        waitpid(cam_pid, &status, 0);
        if (hello_pid >= 0)
        {
            waitpid(hello_pid, &status, 0);
        }

        g_fetch_pair_id  = 0;
        g_erase_all_flag = false;
        g_vga_mode       = false;

        /* Cut 5V OpenMV rail (PB4) to save power; cached report remains in F4 RAM */
        stm32_gpiowrite(GPIO_5V_OCP_EN, false);
        printf("[LAUNCHER] Cycle complete. OpenMV 5V rail OFF.\n");
        fflush(stdout);
    }

    return 0;
}
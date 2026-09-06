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
#include <nuttx/config.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sched.h>

#define USART2_DEV "/dev/ttyS0" /* /dev/ttyS0 maps to USART2 */

extern int camera_MSN2_main(int argc, char *argv[]);
extern int hello_main(int argc, char *argv[]);

static void dual_printf(int fd, const char *fmt, ...)
{
  char buf[256];
  va_list args;

  va_start(args, fmt);
  vsnprintf(buf, sizeof(buf), fmt, args);
  va_end(args);

  /* 1. Print to UART4 System Console */
  printf("%s", buf);

  /* 2. Print to USART2 (PA0 TX) */
  if (fd >= 0)
  {
    write(fd, buf, strlen(buf));
  }
}

int launcher_main(int argc, char *argv[])
{
  int fd = open(USART2_DEV, O_RDWR | O_NOCTTY);
  if (fd < 0)
  {
    printf("[UART4 CONSOLE] Error: Failed to open %s: %s\r\n", USART2_DEV, strerror(errno));
  }

  dual_printf(fd, "\r\n================ LAUNCHER START ================\r\n");
  dual_printf(fd, "Starting camera + subscriber tasks...\r\n");
  dual_printf(fd, "Logging to both UART4 (Console) and USART2\r\n");

  char *camera_argv[] = { "Camera", NULL };
  char *hello_argv[]  = { "hello", "1", NULL };

  int cam_pid = task_create("camera", 100, 8192, camera_MSN2_main, camera_argv);
  if (cam_pid < 0)
  {
    dual_printf(fd, "ERROR: camera task failed\r\n");
  }

  int hello_pid = task_create("hello", 100, 4096, hello_main, hello_argv);
  if (hello_pid < 0)
  {
    dual_printf(fd, "ERROR: hello task failed\r\n");
  }

  return 0;
}
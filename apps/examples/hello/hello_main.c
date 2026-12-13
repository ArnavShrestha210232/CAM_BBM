// /*
//  * hello.c  —  prints ONLY raw hex JPEG bytes, nothing else
//  */

// #include <nuttx/config.h>
// #include <stdio.h>
// #include <stdint.h>
// #include <string.h>
// #include <unistd.h>

// #include "ring_buffer.h"

// int hello_main(int argc, char *argv[])
// {
//   struct image_chunk_s chunk;
//   // /* Loop */
//   // for (int img_count = 0; img_count<5; img_count++)
//   // {
//   int target_cam=1; /* Default to camera1 if not specified */
//   if(argc>1)
//   {
//     target_cam=atoi(argv[1]);
//   }
//   int done = 0;

//   while (!done)
//     {
//       if (rb_read(0,&chunk) != 0)
//         {
//           usleep(1000);
//           continue;
//         }
// /* Filter by camera ID*/
//       if (chunk.frame_id != target_cam)
//           continue;
//       /* Skip metadata chunks silently */
//       if (chunk.is_meta)
//         continue;

//       /* Print raw hex bytes — no address, no label, no newline between chunks */
//       for (uint16_t i = 0; i < chunk.len; i++)
//         printf("%02X", chunk.data[i]);

//       if (chunk.is_last)
//         {
//           printf("\n");   /* single newline at end of full JPEG */
//           done = 1;
//         }
//     }
//   // }

//   return 0;
// }

//Chunks of cam1 and cam2 and cam1 and cam2
// #include <stdio.h>
// #include <unistd.h>
// #include "ring_buffer.h"

// int hello_main(int argc, char *argv[])
// {
//     struct image_chunk_s chunk;
//     printf("[SUBSCRIBER] Starting hex reader...\n");

//     while (1)
//     {
//         for (int cam = 0; cam < NUM_CAMERAS; cam++)
//         {
//             if (rb_read(cam, &chunk) == 0)
//             {
//                 if (chunk.is_meta)
//                 {
//                     printf("\n[CAM %d META] %.*s\n", cam + 1, chunk.len, chunk.data);
//                 }
//                 else
//                 {
//                     printf("[CAM %d DATA] Chunk len %u B | Hex: ", cam + 1, chunk.len);
//                     for (int i = 0; i < chunk.len; i++)
//                     {
//                         printf("%02X ", chunk.data[i]);
//                     }
//                     printf("\n");
//                 }
//             }
//         }
//         usleep(10000); /* 10 ms delay */
//     }

//     return 0;
// }
// #include <stdio.h>
// #include <stdint.h>
// #include <string.h>
// #include <unistd.h>
// #include "ring_buffer.h"

// #define MAX_FRAME_SIZE 16000

// static uint8_t  g_frame_buf[NUM_CAMERAS][MAX_FRAME_SIZE];
// static uint32_t g_frame_len[NUM_CAMERAS];

// int hello_main(int argc, char *argv[])
// {
//     struct image_chunk_s chunk;
//     memset(g_frame_len, 0, sizeof(g_frame_len));

//     printf("[SUBSCRIBER] Starting full frame hex reader...\n");

//     while (1)
//     {
//         for (int cam = 0; cam < NUM_CAMERAS; cam++)
//         {
//             while (rb_read(cam, &chunk) == 0)
//             {
//                 int cam_id = cam + 1;

//                 if (chunk.is_meta)
//                 {
//                     g_frame_len[cam] = 0;
//                     printf("\n[CAM %d META] %.*s\n", cam_id, chunk.len, chunk.data);
//                     continue;
//                 }

//                 /* Append chunk to frame buffer */
//                 if (g_frame_len[cam] + chunk.len <= MAX_FRAME_SIZE)
//                 {
//                     memcpy(&g_frame_buf[cam][g_frame_len[cam]], chunk.data, chunk.len);
//                     g_frame_len[cam] += chunk.len;
//                 }

//                 /* Print the complete image hex sequence in one single block */
//                 if (chunk.is_last)
//                 {
//                     printf("\n[CAM %d FULL JPEG HEX - %u Bytes]:\n", cam_id, g_frame_len[cam]);
//                     for (uint32_t i = 0; i < g_frame_len[cam]; i++)
//                     {
//                         printf("%02X ", g_frame_buf[cam][i]);
//                     }
//                     printf("\n\n");

//                     g_frame_len[cam] = 0;
//                 }
//             }
//         }
//         usleep(10000); /* 10 ms polling delay */
//     }

//     return 0;
// } Fine working code
// #include <stdio.h>
// #include <stdint.h>
// #include <string.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <errno.h>
// #include <termios.h>
// #include "ring_buffer.h"

// #define MAX_FRAME_SIZE 16000

// /* Define your secondary UART path for UART4 (e.g., /dev/ttyS4 or /dev/ttyS1) */
// #define UART4_DEV "/dev/ttyS1"

// static uint8_t  g_frame_buf[NUM_CAMERAS][MAX_FRAME_SIZE];
// static uint32_t g_frame_len[NUM_CAMERAS];

// /* Configure UART4 for 115200 Baud 8N1 */
// static int configure_uart4(const char *dev_path)
// {
//     int fd = open(dev_path, O_RDWR | O_NOCTTY | O_NONBLOCK);
//     if (fd < 0)
//     {
//         fprintf(stderr, "[SUBSCRIBER] Failed to open %s: %s\n", dev_path, strerror(errno));
//         return -1;
//     }

//     struct termios t;
//     tcgetattr(fd, &t);
//     cfsetispeed(&t, B115200);
//     cfsetospeed(&t, B115200);
//     t.c_cflag = CS8 | CREAD | CLOCAL;
//     t.c_iflag = 0;
//     t.c_oflag = 0;
//     t.c_lflag = 0;
//     t.c_cc[VMIN] = 0;
//     t.c_cc[VTIME] = 0;
//     tcsetattr(fd, TCSANOW, &t);

//     fprintf(stderr, "[SUBSCRIBER] UART4 opened (%s) at 115200 baud.\n", dev_path);
//     return fd;
// }

// int hello_main(int argc, char *argv[])
// {
//     struct image_chunk_s chunk;
//     memset(g_frame_len, 0, sizeof(g_frame_len));

//     /* Open UART4 interface connected to Blue Pill OBC */
//     int uart4_fd = configure_uart4(UART4_DEV);
//     if (uart4_fd < 0)
//     {
//         fprintf(stderr, "[SUBSCRIBER] Warning: Proceeding without UART4 output\n");
//     }

//     printf("[SUBSCRIBER] Forwarding full frame JPEG data to UART4...\n");

//     while (1)
//     {
//         for (int cam = 0; cam < NUM_CAMERAS; cam++)
//         {
//             while (rb_read(cam, &chunk) == 0)
//             {
//                 int cam_id = cam + 1;

//                 if (chunk.is_meta)
//                 {
//                     g_frame_len[cam] = 0;
//                     printf("[CAM %d META] %.*s\n", cam_id, chunk.len, chunk.data);

//                     /* Send metadata block over UART4 */
//                     if (uart4_fd >= 0)
//                     {
//                         write(uart4_fd, chunk.data, chunk.len);
//                     }
//                     continue;
//                 }

//                 /* Append chunk to frame buffer */
//                 if (g_frame_len[cam] + chunk.len <= MAX_FRAME_SIZE)
//                 {
//                     memcpy(&g_frame_buf[cam][g_frame_len[cam]], chunk.data, chunk.len);
//                     g_frame_len[cam] += chunk.len;
//                 }

//                 /* When full frame is assembled, transmit complete image to UART4 */
//                 if (chunk.is_last)
//                 {
//                     printf("[CAM %d FULL JPEG] Reassembled %u Bytes -> Transmitting to UART4...\n",
//                            cam_id, g_frame_len[cam]);

//                     /* Option A: Transmit raw binary JPEG buffer to Blue Pill via UART4 */
//                     if (uart4_fd >= 0)
//                     {
//                         write(uart4_fd, g_frame_buf[cam], g_frame_len[cam]);
//                     }

//                     /* Option B (Optional): If you still want to log HEX on serial console UART2 */
//                     /*
//                     for (uint32_t i = 0; i < g_frame_len[cam]; i++)
//                     {
//                         printf("%02X ", g_frame_buf[cam][i]);
//                     }
//                     printf("\n\n");
//                     */

//                     g_frame_len[cam] = 0;
//                 }
//             }
//         }
//         usleep(10000); /* 10 ms polling delay */
//     }

//     if (uart4_fd >= 0)
//     {
//         close(uart4_fd);
//     }

//     return 0;
// }
// #include <stdio.h>
// #include <stdint.h>
// #include <string.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <errno.h>
// #include <termios.h>
// #include <stdbool.h>
// #include <pthread.h>
// #include "ring_buffer.h"

// #define MAX_FRAME_SIZE 16000
// #define UART4_DEV "/dev/ttyS1"

// static uint8_t  g_frame_buf[NUM_CAMERAS][MAX_FRAME_SIZE];
// static uint32_t g_frame_len[NUM_CAMERAS];

// static int configure_uart4(const char *dev_path)
// {
//     int fd = open(dev_path, O_RDWR | O_NOCTTY | O_NONBLOCK);
//     if (fd < 0) return -1;

//     struct termios t;
//     tcgetattr(fd, &t);
//     cfsetispeed(&t, B115200);
//     cfsetospeed(&t, B115200);
//     t.c_cflag = CS8 | CREAD | CLOCAL;
//     t.c_iflag = 0;
//     t.c_oflag = 0;
//     t.c_lflag = 0;
//     t.c_cc[VMIN] = 0;
//     t.c_cc[VTIME] = 0;
//     tcsetattr(fd, TCSANOW, &t);

//     return fd;
// }

// static int rb_read_locked(int cam, struct image_chunk_s *chunk)
// {
//     pthread_mutex_lock(&g_rb_mutex);

//     int ret = rb_read(cam, chunk);

//     pthread_mutex_unlock(&g_rb_mutex);

//     return ret;
// }

// int hello_main(int argc, char *argv[])
// {
//     struct image_chunk_s chunk;
//     memset(g_frame_len, 0, sizeof(g_frame_len));

//     int uart4_fd = configure_uart4(UART4_DEV);

//     pthread_mutex_lock(&g_console_mutex);
//     printf("[SUBSCRIBER] Forwarding full frame JPEG data to UART4 and UART2...\n");
//     fflush(stdout);
//     pthread_mutex_unlock(&g_console_mutex);

//     bool cam_finished[NUM_CAMERAS] = {false};
//     int cameras_completed = 0;

//     while (cameras_completed < NUM_CAMERAS)
//     {
//         for (int cam = 0; cam < NUM_CAMERAS; cam++)
//         {
//             if (cam_finished[cam]) continue;

//             //while (rb_read(cam, &chunk) == 0)
//             while (rb_read_locked(cam, &chunk) == 0)
//             {
//                 int cam_id = cam + 1;

//                 if (chunk.is_meta)
//                 {
//                     g_frame_len[cam] = 0;

//                     pthread_mutex_lock(&g_console_mutex);
//                     printf("[CAM %d META] %.*s\n", cam_id, chunk.len, chunk.data);
//                     fflush(stdout);
//                     pthread_mutex_unlock(&g_console_mutex);

//                     if (uart4_fd >= 0) {
//                         ssize_t w = 0;
//                         while (w < chunk.len) {
//                             ssize_t ret = write(uart4_fd, &chunk.data[w], chunk.len - w);
//                             if (ret > 0) w += ret;
//                             else usleep(1000);
//                         }
//                     }
//                     continue;
//                 }

//                 if (g_frame_len[cam] + chunk.len <= MAX_FRAME_SIZE)
//                 {
//                     memcpy(&g_frame_buf[cam][g_frame_len[cam]], chunk.data, chunk.len);
//                     g_frame_len[cam] += chunk.len;
//                 }

//                 if (chunk.is_last)
//                 {
//                     /* 1. Transmit frame buffer to UART4 reliably */
//                     if (uart4_fd >= 0)
//                     {
//                         ssize_t total_written = 0;
//                         while (total_written < g_frame_len[cam])
//                         {
//                             ssize_t ret = write(uart4_fd, &g_frame_buf[cam][total_written], g_frame_len[cam] - total_written);
//                             if (ret > 0)
//                             {
//                                 total_written += ret;
//                             }
//                             else if (ret < 0 && (errno == EAGAIN || errno == EWOULDBLOCK))
//                             {
//                                 usleep(1000);
//                             }
//                         }

//                         /* 2. Check if this is the final camera image and append 4x FFD9 */
//                         if (cameras_completed + 1 == NUM_CAMERAS)
//                         {
//                             uint8_t extra_eoi[] = {0xFF, 0xD9, 0xFF, 0xD9, 0xFF, 0xD9, 0xFF, 0xD9};
//                             write(uart4_fd, extra_eoi, sizeof(extra_eoi));
//                         }
//                     }

//                     /* 3. Print Hex Dump atomically under console mutex */
//                     pthread_mutex_lock(&g_console_mutex);

//                     printf("[CAM %d FULL JPEG] Reassembled %lu Bytes -> Transmitting to UART4 and UART2...\n",
//                            cam_id, (unsigned long)g_frame_len[cam]);
//                     printf("[CAM %d HEX DUMP START]\n", cam_id);
//                     for (uint32_t i = 0; i < g_frame_len[cam]; i++)
//                     {
//                         printf("%02X", g_frame_buf[cam][i]);
//                     }
//                     printf("\n[CAM %d HEX DUMP END]\n\n", cam_id);
//                     fflush(stdout);

//                     pthread_mutex_unlock(&g_console_mutex);

//                     g_frame_len[cam] = 0;
//                     cam_finished[cam] = true;
//                     cameras_completed++;
//                     break;
//                 }
//             }
//         }
//         usleep(10000);
//     }

//     if (uart4_fd >= 0) close(uart4_fd);

//     pthread_mutex_lock(&g_console_mutex);
//     printf("[SUBSCRIBER] All cameras processed. Exiting cleanly.\n");
//     fflush(stdout);
//     pthread_mutex_unlock(&g_console_mutex);

//     return 0;
// }  This is the latest of the hello_main code 9999
// #include <stdio.h>
// #include <stdint.h>
// #include <string.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <errno.h>
// #include <termios.h>
// #include <stdbool.h>
// #include <pthread.h>
// #include "ring_buffer.h"

// #define MAX_FRAME_SIZE 16000
// #define UART4_DEV "/dev/ttyS2"

// static uint8_t  g_frame_buf[NUM_CAMERAS][MAX_FRAME_SIZE];
// static uint32_t g_frame_len[NUM_CAMERAS];

// static int configure_uart4(const char *dev_path)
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

// static void uart4_write_all(int fd, const void *buf, size_t len)
// {
//     if (fd < 0 || len == 0)
//     {
//         return;
//     }

//     const uint8_t *p = (const uint8_t *)buf;
//     size_t sent = 0;

//     while (sent < len)
//     {
//         ssize_t ret = write(fd, p + sent, len - sent);
//         if (ret > 0)
//         {
//             sent += (size_t)ret;
//         }
//         else if (ret < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR))
//         {
//             usleep(1000);
//         }
//         else
//         {
//             break;
//         }
//     }
// }

// static void uart4_send_hex(int fd, const uint8_t *data, uint32_t len)
// {
//     if (fd < 0 || len == 0)
//     {
//         return;
//     }

//     static const char hex_chars[] = "0123456789ABCDEF";
//     char tx_chunk[512];
//     size_t idx = 0;

//     for (uint32_t i = 0; i < len; i++)
//     {
//         tx_chunk[idx++] = hex_chars[(data[i] >> 4) & 0x0F];
//         tx_chunk[idx++] = hex_chars[data[i] & 0x0F];

//         if (idx == sizeof(tx_chunk))
//         {
//             uart4_write_all(fd, tx_chunk, idx);
//             idx = 0;
//         }
//     }

//     if (idx > 0)
//     {
//         uart4_write_all(fd, tx_chunk, idx);
//     }
// }

// static int rb_read_locked(int cam, struct image_chunk_s *chunk)
// {
//     pthread_mutex_lock(&g_rb_mutex);
//     int ret = rb_read(cam, chunk);
//     pthread_mutex_unlock(&g_rb_mutex);
//     return ret;
// }

// int hello_main(int argc, char *argv[])
// {
//     struct image_chunk_s chunk;
//     memset(g_frame_len, 0, sizeof(g_frame_len));

//     int uart4_fd = configure_uart4(UART4_DEV);

//     pthread_mutex_lock(&g_console_mutex);
//     printf("[SUBSCRIBER] Forwarding ASCII hex JPEG data to UART4 and UART2...\n");
//     fflush(stdout);
//     pthread_mutex_unlock(&g_console_mutex);

//     bool cam_finished[NUM_CAMERAS] = {false};
//     int cameras_completed = 0;

//     while (cameras_completed < NUM_CAMERAS)
//     {
//         for (int cam = 0; cam < NUM_CAMERAS; cam++)
//         {
//             if (cam_finished[cam])
//             {
//                 continue;
//             }

//             while (rb_read_locked(cam, &chunk) == 0)
//             {
//                 int cam_id = cam + 1;

//                 if (chunk.is_meta)
//                 {
//                     g_frame_len[cam] = 0;

//                     pthread_mutex_lock(&g_console_mutex);
//                     printf("[CAM %d META] %.*s\n", cam_id, chunk.len, chunk.data);
//                     fflush(stdout);
//                     pthread_mutex_unlock(&g_console_mutex);
//                     continue;
//                 }

//                 if (g_frame_len[cam] + chunk.len <= MAX_FRAME_SIZE)
//                 {
//                     memcpy(&g_frame_buf[cam][g_frame_len[cam]], chunk.data, chunk.len);
//                     g_frame_len[cam] += chunk.len;
//                 }

//                 if (chunk.is_last)
//                 {
//                     cam_finished[cam] = true;
//                     cameras_completed++;
//                     break;
//                 }
//             }
//         }
//         usleep(10000);
//     }

//     /* Brief pause so camera_worker_thread finishes its final READY log */
//     usleep(50000);

//     for (int cam = 0; cam < NUM_CAMERAS; cam++)
//     {
//         int cam_id = cam + 1;

//         /* Wait 5 seconds after CAM 1 finishes before sending CAM 2 */
//         if (cam > 0)
//         {
//             pthread_mutex_lock(&g_console_mutex);
//             printf("[SUBSCRIBER] Waiting 5 seconds before transmitting CAM %d...\n", cam_id);
//             fflush(stdout);
//             pthread_mutex_unlock(&g_console_mutex);

//             sleep(5);
//         }

//         /* 1. Send ONLY ASCII hex payload out through UART4 */
//         uart4_send_hex(uart4_fd, g_frame_buf[cam], g_frame_len[cam]);

//         /* 2. After the last camera, send 5x FFD9 marker to UART4 */
//         if (cam + 1 == NUM_CAMERAS)
//         {
//             const char *five_eoi = "FFD9FFD9FFD9FFD9FFD9";
//             uart4_write_all(uart4_fd, five_eoi, strlen(five_eoi));
//         }

//         if (uart4_fd >= 0)
//         {
//             tcdrain(uart4_fd);
//         }

//         /* 3. Print debug summary + hex dump to UART2 console */
//         pthread_mutex_lock(&g_console_mutex);
//         printf("[CAM %d FULL JPEG] Reassembled %lu Bytes -> Transmitting hex to UART4 and UART2...\n",
//                cam_id, (unsigned long)g_frame_len[cam]);
//         printf("[CAM %d HEX DUMP START]\n", cam_id);
//         for (uint32_t i = 0; i < g_frame_len[cam]; i++)
//         {
//             printf("%02X", g_frame_buf[cam][i]);
//         }
//         printf("\n[CAM %d HEX DUMP END]\n\n", cam_id);
//         fflush(stdout);
//         pthread_mutex_unlock(&g_console_mutex);
//     }

//     if (uart4_fd >= 0)
//     {
//         close(uart4_fd);
//     }

//     pthread_mutex_lock(&g_console_mutex);
//     printf("[SUBSCRIBER] All cameras processed. Exiting cleanly.\n");
//     fflush(stdout);
//     pthread_mutex_unlock(&g_console_mutex);

//     return 0;
// } Prototype 1

// #include <stdio.h>
// #include <stdint.h>
// #include <string.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <errno.h>
// #include <termios.h>
// #include <stdbool.h>
// #include <pthread.h>
// #include "ring_buffer.h"

// #define MAX_FRAME_SIZE 16000
// #define UART4_DEV      "/dev/ttyS2"
// #define USART6_DEV     "/dev/ttyS3"

// static uint8_t  g_frame_buf[NUM_CAMERAS][MAX_FRAME_SIZE];
// static uint32_t g_frame_len[NUM_CAMERAS];

// static int configure_uart(const char *dev_path)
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

// static void uart_write_all(int fd, const void *buf, size_t len)
// {
//     if (fd < 0 || len == 0)
//     {
//         return;
//     }

//     const uint8_t *p = (const uint8_t *)buf;
//     size_t sent = 0;

//     while (sent < len)
//     {
//         ssize_t ret = write(fd, p + sent, len - sent);
//         if (ret > 0)
//         {
//             sent += (size_t)ret;
//         }
//         else if (ret < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR))
//         {
//             usleep(1000);
//         }
//         else
//         {
//             break;
//         }
//     }
// }

// static void uarts_send_hex(int fd4, int fd6, const uint8_t *data, uint32_t len)
// {
//     if ((fd4 < 0 && fd6 < 0) || len == 0)
//     {
//         return;
//     }

//     static const char hex_chars[] = "0123456789ABCDEF";
//     char tx_chunk[512];
//     size_t idx = 0;

//     for (uint32_t i = 0; i < len; i++)
//     {
//         tx_chunk[idx++] = hex_chars[(data[i] >> 4) & 0x0F];
//         tx_chunk[idx++] = hex_chars[data[i] & 0x0F];

//         if (idx == sizeof(tx_chunk))
//         {
//             // uart_write_all(STDOUT_FILENO, tx_chunk, idx);   // <--- ADDED (UART2)
//             uart_write_all(fd4, tx_chunk, idx);
//             uart_write_all(fd6, tx_chunk, idx);
//             idx = 0;
//         }
//     }

//     if (idx > 0)
//     {
//         // uart_write_all(STDOUT_FILENO, tx_chunk, idx);       // <--- ADDED (UART2)
//         uart_write_all(fd4, tx_chunk, idx);
//         uart_write_all(fd6, tx_chunk, idx);
//     }
// }

// static int rb_read_locked(int cam, struct image_chunk_s *chunk)
// {
//     pthread_mutex_lock(&g_rb_mutex);
//     int ret = rb_read(cam, chunk);
//     pthread_mutex_unlock(&g_rb_mutex);
//     return ret;
// }

// int hello_main(int argc, char *argv[])
// {
//     struct image_chunk_s chunk;
//     memset(g_frame_len, 0, sizeof(g_frame_len));

//     int uart4_fd  = configure_uart(UART4_DEV);
//     int usart6_fd = configure_uart(USART6_DEV);

//     pthread_mutex_lock(&g_console_mutex);
//     printf("[SUBSCRIBER] Forwarding ASCII hex JPEG data to UART4 (/dev/ttyS2), USART6 (/dev/ttyS3), and UART2...\n");
//     fflush(stdout);
//     pthread_mutex_unlock(&g_console_mutex);

//     bool cam_finished[NUM_CAMERAS] = {false};
//     int cameras_completed = 0;

//     while (cameras_completed < NUM_CAMERAS)
//     {
//         for (int cam = 0; cam < NUM_CAMERAS; cam++)
//         {
//             if (cam_finished[cam])
//             {
//                 continue;
//             }

//             while (rb_read_locked(cam, &chunk) == 0)
//             {
//                 int cam_id = cam + 1;

//                 if (chunk.is_meta)
//                 {
//                     g_frame_len[cam] = 0;

//                     pthread_mutex_lock(&g_console_mutex);
//                     printf("[CAM %d META] %.*s\n", cam_id, chunk.len, chunk.data);
//                     fflush(stdout);
//                     pthread_mutex_unlock(&g_console_mutex);
//                     continue;
//                 }

//                 if (g_frame_len[cam] + chunk.len <= MAX_FRAME_SIZE)
//                 {
//                     memcpy(&g_frame_buf[cam][g_frame_len[cam]], chunk.data, chunk.len);
//                     g_frame_len[cam] += chunk.len;
//                 }

//                 if (chunk.is_last)
//                 {
//                     cam_finished[cam] = true;
//                     cameras_completed++;
//                     break;
//                 }
//             }
//         }
//         usleep(10000);
//     }

//     /* Brief pause so camera_worker_thread finishes its final READY log */
//     // usleep(50000);

//     // for (int cam = 0; cam < NUM_CAMERAS; cam++)
//     // {
//     //     int cam_id = cam + 1;

//     //     // /* Wait 5 seconds after CAM 1 finishes before sending CAM 2 */
//     //     // if (cam > 0)
//     //     // {
//     //     //     pthread_mutex_lock(&g_console_mutex);
//     //     //     printf("[SUBSCRIBER] Waiting 5 seconds before transmitting CAM %d...\n", cam_id);
//     //     //     fflush(stdout);
//     //     //     pthread_mutex_unlock(&g_console_mutex);

//     //     //     sleep(5);
//     //     // }

//     //     /* 1. Send ASCII hex payload out through BOTH UART4 and USART6 */
//     //     uarts_send_hex(uart4_fd, usart6_fd, g_frame_buf[cam], g_frame_len[cam]);

//     //     /* 2. After the last camera, send 5x FFD9 marker to BOTH UART4 and USART6 */
//     //     if (cam + 1 == NUM_CAMERAS)
//     //     {
//     //         const char *five_eoi = "FFD9FFD9FFD9FFD9FFD9";
//     //         uart_write_all(uart4_fd, five_eoi, strlen(five_eoi));
//     //         uart_write_all(usart6_fd, five_eoi, strlen(five_eoi));
//     //     }

//     //     if (uart4_fd >= 0)  tcdrain(uart4_fd);
//     //     if (usart6_fd >= 0) tcdrain(usart6_fd);
//     //     tcdrain(STDOUT_FILENO);                                        // <--- ADD THIS

//     //     /* 3. Print debug summary + hex dump to UART2 console */
//     //     pthread_mutex_lock(&g_console_mutex);
//     //     printf("[CAM %d FULL JPEG] Reassembled %lu Bytes -> Transmitting hex to UART4, USART6, and UART2...\n",
//     //            cam_id, (unsigned long)g_frame_len[cam]);
//     //     printf("[CAM %d HEX DUMP START]\n", cam_id);
//     //     for (uint32_t i = 0; i < g_frame_len[cam]; i++)
//     //     {
//     //         printf("%02X", g_frame_buf[cam][i]);
//     //     }
//     //     printf("\n[CAM %d HEX DUMP END]\n\n", cam_id);
//     //     fflush(stdout);
//     //     pthread_mutex_unlock(&g_console_mutex);
//     // }
//     /* 1. Send ASCII hex + 5x FFD9 out through UART4 and USART6 back-to-back */
//     for (int cam = 0; cam < NUM_CAMERAS; cam++)
//     {
//         uarts_send_hex(uart4_fd, usart6_fd, g_frame_buf[cam], g_frame_len[cam]);

//         if (cam + 1 == NUM_CAMERAS)
//         {
//             const char *five_eoi = "FFD9FFD9FFD9FFD9FFD9";
//             uart_write_all(uart4_fd, five_eoi, strlen(five_eoi));
//             uart_write_all(usart6_fd, five_eoi, strlen(five_eoi));
//         }
//     }

//     if (uart4_fd >= 0)  tcdrain(uart4_fd);
//     if (usart6_fd >= 0) tcdrain(usart6_fd);

//     /* 2. Your exact original UART2 debug print (runs right after UART4 & USART6 finish) */
//     for (int cam = 0; cam < NUM_CAMERAS; cam++)
//     {
//         int cam_id = cam + 1;
//         pthread_mutex_lock(&g_console_mutex);
//         printf("[CAM %d FULL JPEG] Reassembled %lu Bytes -> Transmitting hex to UART4, USART6, and UART2...\n",
//                cam_id, (unsigned long)g_frame_len[cam]);
//         printf("[CAM %d HEX DUMP START]\n", cam_id);
//         for (uint32_t i = 0; i < g_frame_len[cam]; i++)
//         {
//             printf("%02X", g_frame_buf[cam][i]);
//         }
//         printf("\n[CAM %d HEX DUMP END]\n\n", cam_id);
//         fflush(stdout);
//         pthread_mutex_unlock(&g_console_mutex);
//     }

//     if (uart4_fd >= 0)  close(uart4_fd);
//     if (usart6_fd >= 0) close(usart6_fd);

//     pthread_mutex_lock(&g_console_mutex);
//     printf("[SUBSCRIBER] All cameras processed. Exiting cleanly.\n");
//     fflush(stdout);
//     pthread_mutex_unlock(&g_console_mutex);

//     return 0;
// } Prototype 2
// #include <stdio.h>
// #include <stdint.h>
// #include <string.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <errno.h>
// #include <termios.h>
// #include <stdbool.h>
// #include <pthread.h>
// #include "ring_buffer.h"

// #define MAX_FRAME_SIZE 16000
// #define UART4_DEV      "/dev/ttyS2"
// #define USART6_DEV     "/dev/ttyS3"

// static uint8_t  g_frame_buf[NUM_CAMERAS][MAX_FRAME_SIZE];
// static uint32_t g_frame_len[NUM_CAMERAS];

// static int configure_uart(const char *dev_path)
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

// static void uart_write_all(int fd, const void *buf, size_t len)
// {
//     if (fd < 0 || len == 0)
//     {
//         return;
//     }

//     const uint8_t *p = (const uint8_t *)buf;
//     size_t sent = 0;

//     while (sent < len)
//     {
//         ssize_t ret = write(fd, p + sent, len - sent);
//         if (ret > 0)
//         {
//             sent += (size_t)ret;
//         }
//         else if (ret < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR))
//         {
//             usleep(1000);
//         }
//         else
//         {
//             break;
//         }
//     }
// }

// static int rb_read_locked(int cam, struct image_chunk_s *chunk)
// {
//     pthread_mutex_lock(&g_rb_mutex);
//     int ret = rb_read(cam, chunk);
//     pthread_mutex_unlock(&g_rb_mutex);
//     return ret;
// }

// int hello_main(int argc, char *argv[])
// {
//     (void)argc;
//     (void)argv;

//     struct image_chunk_s chunk;
//     memset(g_frame_len, 0, sizeof(g_frame_len));

//     int uart4_fd  = configure_uart(UART4_DEV);
//     int usart6_fd = configure_uart(USART6_DEV);

//     pthread_mutex_lock(&g_console_mutex);
//     printf("[SUBSCRIBER] Forwarding RAW binary JPEG data to UART4 (/dev/ttyS2) and USART6 (/dev/ttyS3)...\n");
//     fflush(stdout);
//     pthread_mutex_unlock(&g_console_mutex);

//     bool cam_finished[NUM_CAMERAS] = {false};
//     int cameras_completed = 0;

//     while (cameras_completed < NUM_CAMERAS)
//     {
//         for (int cam = 0; cam < NUM_CAMERAS; cam++)
//         {
//             if (cam_finished[cam])
//             {
//                 continue;
//             }

//             while (rb_read_locked(cam, &chunk) == 0)
//             {
//                 int cam_id = cam + 1;

//                 if (chunk.is_meta)
//                 {
//                     g_frame_len[cam] = 0;

//                     pthread_mutex_lock(&g_console_mutex);
//                     printf("[CAM %d META] %.*s\n", cam_id, chunk.len, chunk.data);
//                     fflush(stdout);
//                     pthread_mutex_unlock(&g_console_mutex);
//                     continue;
//                 }

//                 if (g_frame_len[cam] + chunk.len <= MAX_FRAME_SIZE)
//                 {
//                     memcpy(&g_frame_buf[cam][g_frame_len[cam]], chunk.data, chunk.len);
//                     g_frame_len[cam] += chunk.len;
//                 }

//                 if (chunk.is_last)
//                 {
//                     cam_finished[cam] = true;
//                     cameras_completed++;
//                     break;
//                 }
//             }
//         }
//         usleep(10000);
//     }

//     /* 1. Send RAW BINARY JPEG bytes directly to UART4 and USART6 (no ASCII conversion) */
//     for (int cam = 0; cam < NUM_CAMERAS; cam++)
//     {
//         uart_write_all(uart4_fd,  g_frame_buf[cam], g_frame_len[cam]);
//         uart_write_all(usart6_fd, g_frame_buf[cam], g_frame_len[cam]);

//         /* Raw binary 5x EOI marker (0xFF 0xD9 x5) after the final camera */
//         if (cam + 1 == NUM_CAMERAS)
//         {
//             static const uint8_t five_eoi_raw[10] = {
//                 0xFF, 0xD9, 0xFF, 0xD9, 0xFF, 0xD9, 0xFF, 0xD9, 0xFF, 0xD9
//             };
//             uart_write_all(uart4_fd,  five_eoi_raw, sizeof(five_eoi_raw));
//             uart_write_all(usart6_fd, five_eoi_raw, sizeof(five_eoi_raw));
//         }
//     }

//     if (uart4_fd >= 0)  tcdrain(uart4_fd);
//     if (usart6_fd >= 0) tcdrain(usart6_fd);

//     /* 2. UART2 debug console hex dump (for Script Communicator / terminal inspection) */
//     for (int cam = 0; cam < NUM_CAMERAS; cam++)
//     {
//         int cam_id = cam + 1;
//         pthread_mutex_lock(&g_console_mutex);
//         printf("[CAM %d FULL JPEG] Reassembled %lu Bytes -> Transmitted raw binary to UART4 & USART6\n",
//                cam_id, (unsigned long)g_frame_len[cam]);
//         printf("[CAM %d HEX DUMP START]\n", cam_id);
//         for (uint32_t i = 0; i < g_frame_len[cam]; i++)
//         {
//             printf("%02X", g_frame_buf[cam][i]);
//         }
//         printf("\n[CAM %d HEX DUMP END]\n\n", cam_id);
//         fflush(stdout);
//         pthread_mutex_unlock(&g_console_mutex);
//     }

//     if (uart4_fd >= 0)  close(uart4_fd);
//     if (usart6_fd >= 0) close(usart6_fd);

//     pthread_mutex_lock(&g_console_mutex);
//     printf("[SUBSCRIBER] All cameras processed. Exiting cleanly.\n");
//     fflush(stdout);
//     pthread_mutex_unlock(&g_console_mutex);

//     return 0;
// } working vga, qvga, delete, id, report done buffer size could not hold VGA in RGB
// #include <stdio.h>
// #include <stdint.h>
// #include <string.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <errno.h>
// #include <termios.h>
// #include <stdbool.h>
// #include <pthread.h>
// #include "ring_buffer.h"

// #define MAX_FRAME_SIZE 34816u
// #define UART4_DEV      "/dev/ttyS2"
// #define USART6_DEV     "/dev/ttyS3"

// /* Single shared 34 KB buffer reused sequentially per camera to stay within 112 KB SRAM */
// static uint8_t g_frame_buf[MAX_FRAME_SIZE];

// static int configure_uart(const char *dev_path)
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

// static void uart_write_all(int fd, const void *buf, size_t len)
// {
//     if (fd < 0 || len == 0)
//     {
//         return;
//     }

//     const uint8_t *p = (const uint8_t *)buf;
//     size_t sent = 0;

//     while (sent < len)
//     {
//         ssize_t ret = write(fd, p + sent, len - sent);
//         if (ret > 0)
//         {
//             sent += (size_t)ret;
//         }
//         else if (ret < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR))
//         {
//             usleep(1000);
//         }
//         else
//         {
//             break;
//         }
//     }
// }

// static int rb_read_locked(int cam, struct image_chunk_s *chunk)
// {
//     pthread_mutex_lock(&g_rb_mutex);
//     int ret = rb_read(cam, chunk);
//     pthread_mutex_unlock(&g_rb_mutex);
//     return ret;
// }

// int hello_main(int argc, char *argv[])
// {
//     (void)argc;
//     (void)argv;

//     struct image_chunk_s chunk;

//     int uart4_fd  = configure_uart(UART4_DEV);
//     int usart6_fd = configure_uart(USART6_DEV);

//     pthread_mutex_lock(&g_console_mutex);
//     printf("[SUBSCRIBER] Forwarding RAW binary JPEG data to UART4 (/dev/ttyS2) and USART6 (/dev/ttyS3)...\n");
//     fflush(stdout);
//     pthread_mutex_unlock(&g_console_mutex);

//     for (int cam = 0; cam < NUM_CAMERAS; cam++)
//     {
//         int cam_id = cam + 1;
//         uint32_t frame_len = 0;
//         bool overflow = false;

//         /* 1. Drain all chunks for this camera from its ring buffer */
//         while (1)
//         {
//             if (rb_read_locked(cam, &chunk) == 0)
//             {
//                 if (chunk.is_meta)
//                 {
//                     frame_len = 0;
//                     overflow  = false;

//                     pthread_mutex_lock(&g_console_mutex);
//                     printf("[CAM %d META] %.*s\n", cam_id, chunk.len, chunk.data);
//                     fflush(stdout);
//                     pthread_mutex_unlock(&g_console_mutex);
//                     continue;
//                 }

//                 if (frame_len + chunk.len <= MAX_FRAME_SIZE)
//                 {
//                     memcpy(&g_frame_buf[frame_len], chunk.data, chunk.len);
//                     frame_len += chunk.len;
//                 }
//                 else if (!overflow)
//                 {
//                     overflow = true;
//                     pthread_mutex_lock(&g_console_mutex);
//                     printf("[CAM %d ERR] Frame exceeded MAX_FRAME_SIZE (%u B) — truncated!\n",
//                            cam_id, (unsigned)MAX_FRAME_SIZE);
//                     fflush(stdout);
//                     pthread_mutex_unlock(&g_console_mutex);
//                 }

//                 if (chunk.is_last)
//                 {
//                     break;
//                 }
//             }
//             else
//             {
//                 usleep(5000);
//             }
//         }

//         /* 2. Send RAW BINARY JPEG bytes directly to UART4 and USART6 */
//         uart_write_all(uart4_fd,  g_frame_buf, frame_len);
//         uart_write_all(usart6_fd, g_frame_buf, frame_len);

//         /* Raw binary 5x EOI marker (0xFF 0xD9 x5) after the final camera */
//         if (cam + 1 == NUM_CAMERAS)
//         {
//             static const uint8_t five_eoi_raw[10] = {
//                 0xFF, 0xD9, 0xFF, 0xD9, 0xFF, 0xD9, 0xFF, 0xD9, 0xFF, 0xD9
//             };
//             uart_write_all(uart4_fd,  five_eoi_raw, sizeof(five_eoi_raw));
//             uart_write_all(usart6_fd, five_eoi_raw, sizeof(five_eoi_raw));
//         }

//         if (uart4_fd >= 0)  tcdrain(uart4_fd);
//         if (usart6_fd >= 0) tcdrain(usart6_fd);

//         /* 3. UART2 debug console hex dump */
//         pthread_mutex_lock(&g_console_mutex);
//         printf("[CAM %d FULL JPEG] Reassembled %lu Bytes -> Transmitted raw binary to UART4 & USART6\n",
//                cam_id, (unsigned long)frame_len);
//         printf("[CAM %d HEX DUMP START]\n", cam_id);
//         for (uint32_t i = 0; i < frame_len; i++)
//         {
//             printf("%02X", g_frame_buf[i]);
//         }
//         printf("\n[CAM %d HEX DUMP END]\n\n", cam_id);
//         fflush(stdout);
//         pthread_mutex_unlock(&g_console_mutex);
//     }

//     if (uart4_fd >= 0)  close(uart4_fd);
//     if (usart6_fd >= 0) close(usart6_fd);

//     pthread_mutex_lock(&g_console_mutex);
//     printf("[SUBSCRIBER] All cameras processed. Exiting cleanly.\n");
//     fflush(stdout);
//     pthread_mutex_unlock(&g_console_mutex);

//     return 0;
// } did not work on one board could be the data storage in NIR buffer pinhole data vs normal lens
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <stdbool.h>
#include <pthread.h>
#include "ring_buffer.h"

#define MAX_FRAME_SIZE 34816u
#define UART4_DEV      "/dev/ttyS2"
#define USART6_DEV     "/dev/ttyS3"

/* Single shared 34 KB buffer reused sequentially per camera to stay within 112 KB SRAM */
static uint8_t g_frame_buf[MAX_FRAME_SIZE];

/* Signals camera_MSN2 that CAM 1 has been drained & sent, so CAM 2 can start streaming */
volatile bool g_cam1_done_by_hello = false;

static int configure_uart(const char *dev_path)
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

static void uart_write_all(int fd, const void *buf, size_t len)
{
    if (fd < 0 || len == 0)
    {
        return;
    }

    const uint8_t *p = (const uint8_t *)buf;
    size_t sent = 0;

    while (sent < len)
    {
        ssize_t ret = write(fd, p + sent, len - sent);
        if (ret > 0)
        {
            sent += (size_t)ret;
        }
        else if (ret < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR))
        {
            usleep(1000);
        }
        else
        {
            break;
        }
    }
}

static int rb_read_locked(int cam, struct image_chunk_s *chunk)
{
    pthread_mutex_lock(&g_rb_mutex);
    int ret = rb_read(cam, chunk);
    pthread_mutex_unlock(&g_rb_mutex);
    return ret;
}

int hello_main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    struct image_chunk_s chunk;
    g_cam1_done_by_hello = false;

    int uart4_fd  = configure_uart(UART4_DEV);
    int usart6_fd = configure_uart(USART6_DEV);

    pthread_mutex_lock(&g_console_mutex);
    printf("[SUBSCRIBER] Forwarding RAW binary JPEG data to UART4 (/dev/ttyS2) and USART6 (/dev/ttyS3)...\n");
    fflush(stdout);
    pthread_mutex_unlock(&g_console_mutex);

    for (int cam = 0; cam < NUM_CAMERAS; cam++)
    {
        int cam_id = cam + 1;
        uint32_t frame_len = 0;
        bool overflow = false;

        /* 1. Drain all chunks for this camera from its ring buffer */
        while (1)
        {
            if (rb_read_locked(cam, &chunk) == 0)
            {
                if (chunk.is_meta)
                {
                    frame_len = 0;
                    overflow  = false;

                    pthread_mutex_lock(&g_console_mutex);
                    printf("[CAM %d META] %.*s\n", cam_id, chunk.len, chunk.data);
                    fflush(stdout);
                    pthread_mutex_unlock(&g_console_mutex);
                    continue;
                }

                if (frame_len + chunk.len <= MAX_FRAME_SIZE)
                {
                    memcpy(&g_frame_buf[frame_len], chunk.data, chunk.len);
                    frame_len += chunk.len;
                }
                else if (!overflow)
                {
                    overflow = true;
                    pthread_mutex_lock(&g_console_mutex);
                    printf("[CAM %d ERR] Frame exceeded MAX_FRAME_SIZE (%u B) — truncated!\n",
                           cam_id, (unsigned)MAX_FRAME_SIZE);
                    fflush(stdout);
                    pthread_mutex_unlock(&g_console_mutex);
                }

                if (chunk.is_last)
                {
                    break;
                }
            }
            else
            {
                usleep(5000);
            }
        }

        /* 2. Send RAW BINARY JPEG bytes directly to UART4 and USART6 */
        uart_write_all(uart4_fd,  g_frame_buf, frame_len);
        uart_write_all(usart6_fd, g_frame_buf, frame_len);

        /* Raw binary 5x EOI marker (0xFF 0xD9 x5) after the final camera */
        if (cam + 1 == NUM_CAMERAS)
        {
            static const uint8_t five_eoi_raw[10] = {
                0xFF, 0xD9, 0xFF, 0xD9, 0xFF, 0xD9, 0xFF, 0xD9, 0xFF, 0xD9
            };
            uart_write_all(uart4_fd,  five_eoi_raw, sizeof(five_eoi_raw));
            uart_write_all(usart6_fd, five_eoi_raw, sizeof(five_eoi_raw));
        }

        if (uart4_fd >= 0)  tcdrain(uart4_fd);
        if (usart6_fd >= 0) tcdrain(usart6_fd);

        /* 3. UART2 debug console hex dump */
        pthread_mutex_lock(&g_console_mutex);
        printf("[CAM %d FULL JPEG] Reassembled %lu Bytes -> Transmitted raw binary to UART4 & USART6\n",
               cam_id, (unsigned long)frame_len);
        printf("[CAM %d HEX DUMP START]\n", cam_id);
        for (uint32_t i = 0; i < frame_len; i++)
        {
            printf("%02X", g_frame_buf[i]);
        }
        printf("\n[CAM %d HEX DUMP END]\n\n", cam_id);
        fflush(stdout);
        pthread_mutex_unlock(&g_console_mutex);

        if (cam == 0)
        {
            g_cam1_done_by_hello = true;
        }
    }

    if (uart4_fd >= 0)  close(uart4_fd);
    if (usart6_fd >= 0) close(usart6_fd);

    pthread_mutex_lock(&g_console_mutex);
    printf("[SUBSCRIBER] All cameras processed. Exiting cleanly.\n");
    fflush(stdout);
    pthread_mutex_unlock(&g_console_mutex);

    return 0;
}
// #include <stdio.h>
// #include <stdint.h>
// #include <string.h>
// #include <unistd.h>
// #include "ring_buffer.h"

// #define MAX_FRAME_SIZE 40000

// static uint8_t  g_frame_buf[NUM_CAMERAS][MAX_FRAME_SIZE];
// static uint32_t g_frame_len[NUM_CAMERAS];

// static void print_clean_hex(int camera_id, const uint8_t *data, uint32_t len)
// {
//     printf("\n==================== [CAM %d] COMPLETE FRAME (%lu B) ====================\n", 
//            camera_id, (unsigned long)len);

//     for (uint32_t i = 0; i < len; i++)
//     {
//         if (i % 16 == 0)
//         {
//             printf("\n%04X: ", i);
//         }
//         printf("%02X ", data[i]);
//     }

//     printf("\n=======================================================================\n\n");
// }

// int hello_main(int argc, char *argv[])
// {
//     struct image_chunk_s chunk;

//     memset(g_frame_len, 0, sizeof(g_frame_len));
//     printf("[SUBSCRIBER] Listening for full image frames...\n");

//     while (1)
//     {
//         for (int cam = 0; cam < NUM_CAMERAS; cam++)
//         {
//             if (rb_read(cam, &chunk) == 0)
//             {
//                 int cam_id = cam + 1;

//                 if (chunk.is_meta)
//                 {
//                     /* Reset frame buffer for incoming image */
//                     g_frame_len[cam] = 0;
//                     printf("[CAM %d] Metadata: %.*s\n", cam_id, chunk.len, chunk.data);
//                     continue;
//                 }

//                 /* Append chunk data to camera frame buffer */
//                 if (g_frame_len[cam] + chunk.len <= MAX_FRAME_SIZE)
//                 {
//                     memcpy(&g_frame_buf[cam][g_frame_len[cam]], chunk.data, chunk.len);
//                     g_frame_len[cam] += chunk.len;
//                 }

//                 /* Print complete image when final chunk arrives */
//                 if (chunk.is_last)
//                 {
//                     print_clean_hex(cam_id, g_frame_buf[cam], g_frame_len[cam]);
//                     g_frame_len[cam] = 0;
//                 }
//             }
//         }

//         usleep(5000);
//     }

//     return 0;
// }
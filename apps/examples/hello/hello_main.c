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
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <stdbool.h>
#include "ring_buffer.h"

#define MAX_FRAME_SIZE 16000
#define UART4_DEV "/dev/ttyS1"

static uint8_t  g_frame_buf[NUM_CAMERAS][MAX_FRAME_SIZE];
static uint32_t g_frame_len[NUM_CAMERAS];

static int configure_uart4(const char *dev_path)
{
    int fd = open(dev_path, O_RDWR | O_NOCTTY | O_NONBLOCK);
    if (fd < 0) return -1;

    struct termios t;
    tcgetattr(fd, &t);
    cfsetispeed(&t, B115200);
    cfsetospeed(&t, B115200);
    t.c_cflag = CS8 | CREAD | CLOCAL;
    t.c_iflag = 0;
    t.c_oflag = 0;
    t.c_lflag = 0;
    t.c_cc[VMIN] = 0;
    t.c_cc[VTIME] = 0;
    tcsetattr(fd, TCSANOW, &t);

    return fd;
}

int hello_main(int argc, char *argv[])
{
    struct image_chunk_s chunk;
    memset(g_frame_len, 0, sizeof(g_frame_len));

    int uart4_fd = configure_uart4(UART4_DEV);

    pthread_mutex_lock(&g_console_mutex);
    printf("[SUBSCRIBER] Forwarding full frame JPEG data to UART4 and UART2...\n");
    fflush(stdout);
    pthread_mutex_unlock(&g_console_mutex);

    bool cam_finished[NUM_CAMERAS] = {false};
    int cameras_completed = 0;

    while (cameras_completed < NUM_CAMERAS)
    {
        for (int cam = 0; cam < NUM_CAMERAS; cam++)
        {
            if (cam_finished[cam]) continue;

            while (rb_read(cam, &chunk) == 0)
            {
                int cam_id = cam + 1;

                if (chunk.is_meta)
                {
                    g_frame_len[cam] = 0;

                    pthread_mutex_lock(&g_console_mutex);
                    printf("[CAM %d META] %.*s\n", cam_id, chunk.len, chunk.data);
                    fflush(stdout);
                    pthread_mutex_unlock(&g_console_mutex);

                    if (uart4_fd >= 0) {
                        ssize_t w = 0;
                        while (w < chunk.len) {
                            ssize_t ret = write(uart4_fd, &chunk.data[w], chunk.len - w);
                            if (ret > 0) w += ret;
                            else usleep(1000);
                        }
                    }
                    continue;
                }

                if (g_frame_len[cam] + chunk.len <= MAX_FRAME_SIZE)
                {
                    memcpy(&g_frame_buf[cam][g_frame_len[cam]], chunk.data, chunk.len);
                    g_frame_len[cam] += chunk.len;
                }

                if (chunk.is_last)
                {
                    /* 1. Transmit to UART4 reliably */
                    if (uart4_fd >= 0)
                    {
                        ssize_t total_written = 0;
                        while (total_written < g_frame_len[cam])
                        {
                            ssize_t ret = write(uart4_fd, &g_frame_buf[cam][total_written], g_frame_len[cam] - total_written);
                            if (ret > 0)
                            {
                                total_written += ret;
                            }
                            else if (ret < 0 && (errno == EAGAIN || errno == EWOULDBLOCK))
                            {
                                usleep(1000);
                            }
                        }
                    }

                    /* 2. Print Hex Dump atomically under console mutex */
                    pthread_mutex_lock(&g_console_mutex);

                    printf("[CAM %d FULL JPEG] Reassembled %lu Bytes -> Transmitting to UART4 and UART2...\n",
                           cam_id, g_frame_len[cam]);
                    printf("[CAM %d HEX DUMP START]\n", cam_id);
                    for (uint32_t i = 0; i < g_frame_len[cam]; i++)
                    {
                        printf("%02X", g_frame_buf[cam][i]);
                    }
                    printf("\n[CAM %d HEX DUMP END]\n\n", cam_id);
                    fflush(stdout);

                    pthread_mutex_unlock(&g_console_mutex);

                    g_frame_len[cam] = 0;
                    cam_finished[cam] = true;
                    cameras_completed++;
                    break;
                }
            }
        }
        usleep(10000);
    }

    if (uart4_fd >= 0) close(uart4_fd);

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
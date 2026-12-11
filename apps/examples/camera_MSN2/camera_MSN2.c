// #include <nuttx/config.h>
// #include <stdio.h>
// #include <stdint.h>
// #include <stdlib.h>
// #include <string.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <errno.h>
// #include <termios.h>
// #include <pthread.h>

// #include <nuttx/spi/spi.h>

// struct spi_dev_s;
// extern struct spi_dev_s *stm32_spibus_initialize(int bus);

// #include "ring_buffer.h"
// #include <semaphore.h>

// static sem_t g_subscriber_done_sem;

// #define SPI_FREQ 4000000
// #define SPI_MODE SPIDEV_MODE0

// #define CMD_HANDSHAKE 0x01
// #define CMD_CAPTURE 0x02
// #define ACK_BYTE 0xAA

// #define IMG_BUF_SIZE (16000u)
// #define SPI_XFER_SIZE CHUNK_SIZE
// #define SPI_SYNC_BYTES (1024u)
// #define META_BUF_SIZE (128u)

// #define HANDSHAKE_TRIES 5
// #define HANDSHAKE_POLLS 50
// #define ACK_POLLS 300
// #define ACK_POLL_US 10000
// #define SIZE_POLLS 50
// #define SIZE_POLL_US 10000

// #define SPI_CS_DELAY_US 25000u

// static pthread_mutex_t g_rb_mutex = PTHREAD_MUTEX_INITIALIZER;

// typedef struct
// {
//   int camera_id;
//   const char *uart_dev;
//   const char *uart_dev2; /* Secondary UART interface (e.g. /dev/ttyS4) */
//   int spi_bus;

//   uint8_t *image_buf;
//   uint8_t spi_rx[SPI_XFER_SIZE];
//   uint8_t spi_tx[SPI_XFER_SIZE];
//   char meta_buf[META_BUF_SIZE];
// } camera_ctx_t;

// static void rb_push(int cam_index, const struct image_chunk_s *c)
// {
//   while (1)
//   {
//     pthread_mutex_lock(&g_rb_mutex);
//     int res = rb_write(cam_index, c);
//     pthread_mutex_unlock(&g_rb_mutex);

//     if (res == 0)
//     {
//       break;
//     }
//     usleep(500);
//   }
// }

// /* Transmits byte to primary UART and optional secondary UART */
// static void uart_write_byte(int fd1, int fd2, uint8_t v)
// {
//   if (fd1 >= 0)
//   {
//     write(fd1, &v, 1);
//   }
//   if (fd2 >= 0)
//   {
//     write(fd2, &v, 1);
//   }
// }

// static int uart_read_byte(int fd, uint8_t *v, int retries, int delay_us)
// {
//   for (int t = 0; t < retries; t++)
//   {
//     if (read(fd, v, 1) == 1)
//       return 0;
//     if (delay_us > 0)
//       usleep(delay_us);
//   }
//   return -1;
// }

// static int uart_read_exact(int id, int fd, uint8_t *buf, int len,
//                            int retries, int delay_us)
// {
//   for (int i = 0; i < len; i++)
//   {
//     if (uart_read_byte(fd, &buf[i], retries, delay_us) < 0)
//     {
//       fprintf(stderr, "[CAM %d] uart_read_exact timeout at byte %d/%d\n", id, i, len);
//       return -1;
//     }
//   }
//   return 0;
// }

// static void uart_flush(int fd)
// {
//   if (fd < 0)
//     return;
//   uint8_t d;
//   while (read(fd, &d, 1) == 1)
//     ;
//   tcflush(fd, TCIFLUSH);
// }

// static void uart_configure(int id, int fd)
// {
//   struct termios t;
//   tcgetattr(fd, &t);
//   cfsetispeed(&t, B115200);
//   cfsetospeed(&t, B115200);
//   t.c_cflag = CS8 | CREAD | CLOCAL;
//   t.c_iflag = 0;
//   t.c_oflag = 0;
//   t.c_lflag = 0;
//   t.c_cc[VMIN] = 0;
//   t.c_cc[VTIME] = 0;
//   tcsetattr(fd, TCSANOW, &t);
//   fprintf(stderr, "[CAM %d][UART] Configured 115200 8N1 non-blocking\n", id);
// }

// static int uart_handshake(int id, int fd1, int fd2)
// {
//   uint8_t rx;

//   fprintf(stderr, "[CAM %d][UART] handshake start\n", id);

//   for (int attempt = 0; attempt < HANDSHAKE_TRIES; attempt++)
//   {
//     uart_flush(fd1);
//     if (fd2 >= 0)
//       uart_flush(fd2);

//     uart_write_byte(fd1, fd2, CMD_HANDSHAKE);
//     fprintf(stderr, "[CAM %d] TX handshake attempt %d\n", id, attempt + 1);

//     for (int p = 0; p < HANDSHAKE_POLLS; p++)
//     {
//       if (uart_read_byte(fd1, &rx, 1, 0) == 0 && rx == ACK_BYTE)
//       {
//         uart_flush(fd1);
//         if (fd2 >= 0)
//           uart_flush(fd2);
//         fprintf(stderr, "[CAM %d][UART] HANDSHAKE OK\n", id);
//         return 0;
//       }
//       usleep(100000);
//     }
//   }

//   fprintf(stderr, "[CAM %d][UART] HANDSHAKE FAILED\n", id);
//   return -1;
// }

// static int spi_read_image(camera_ctx_t *ctx, struct spi_dev_s *spi_dev, uint32_t img_size)
// {
//   uint32_t remaining;
//   uint32_t offset;

//   memset(ctx->spi_tx, 0x00, SPI_XFER_SIZE);

//   SPI_LOCK(spi_dev, true);
//   SPI_SETMODE(spi_dev, SPI_MODE);
//   SPI_SETBITS(spi_dev, 8);
//   SPI_SETFREQUENCY(spi_dev, SPI_FREQ);
//   SPI_SELECT(spi_dev, 0, true);

//   remaining = SPI_SYNC_BYTES;
//   while (remaining > 0)
//   {
//     uint32_t xfer = (remaining < SPI_XFER_SIZE) ? remaining : SPI_XFER_SIZE;
//     memset(ctx->spi_rx, 0, SPI_XFER_SIZE);
//     SPI_EXCHANGE(spi_dev, ctx->spi_tx, ctx->spi_rx, xfer);
//     remaining -= xfer;
//   }
//   fprintf(stderr, "[CAM %d][SPI] %u sync bytes discarded\n", ctx->camera_id, SPI_SYNC_BYTES);

//   remaining = img_size;
//   offset = 0;
//   while (remaining > 0)
//   {
//     uint32_t xfer = (remaining < SPI_XFER_SIZE) ? remaining : SPI_XFER_SIZE;
//     memset(ctx->spi_rx, 0, SPI_XFER_SIZE);
//     SPI_EXCHANGE(spi_dev, ctx->spi_tx, ctx->spi_rx, xfer);
//     memcpy(&ctx->image_buf[offset], ctx->spi_rx, xfer);
//     offset += xfer;
//     remaining -= xfer;
//   }

//   SPI_SELECT(spi_dev, 0, false);
//   SPI_LOCK(spi_dev, false);

//   return 0;
// }

// static uint8_t g_cam1_img_buf[IMG_BUF_SIZE];
// static uint8_t g_cam2_img_buf[IMG_BUF_SIZE];

// static void *camera_worker_thread(void *arg)
// {
//   camera_ctx_t *ctx = (camera_ctx_t *)arg;
//   int id = ctx->camera_id;
//   int cam_idx = id - 1; /* 0-based array index for ring buffer */

//   fprintf(stderr, "\n[CAM %d] Worker thread started\n", id);

//   int uart_fd = open(ctx->uart_dev, O_RDWR | O_NOCTTY | O_NONBLOCK);
//   if (uart_fd < 0)
//   {
//     fprintf(stderr, "[CAM %d] UART open failed (%s): %s\n", id, ctx->uart_dev, strerror(errno));
//     return NULL;
//   }
//   uart_configure(id, uart_fd);
//   uart_flush(uart_fd);

//   int uart_fd2 = -1;
//   if (ctx->uart_dev2 != NULL)
//   {
//     uart_fd2 = open(ctx->uart_dev2, O_RDWR | O_NOCTTY | O_NONBLOCK);
//     if (uart_fd2 >= 0)
//     {
//       uart_configure(id, uart_fd2);
//       uart_flush(uart_fd2);
//     }
//     else
//     {
//       fprintf(stderr, "[CAM %d] Secondary UART open failed (%s): %s\n", id, ctx->uart_dev2, strerror(errno));
//     }
//   }

//   struct spi_dev_s *spi = stm32_spibus_initialize(ctx->spi_bus);
//   if (!spi)
//   {
//     fprintf(stderr, "[CAM %d] SPI init failed (bus %d)\n", id, ctx->spi_bus);
//     goto cleanup;
//   }
//   fprintf(stderr, "[CAM %d] SPI%d ready\n", id, ctx->spi_bus);

//   if (uart_handshake(id, uart_fd, uart_fd2) < 0)
//   {
//     goto cleanup;
//   }

//   fprintf(stderr, "\n[CAM %d] ========== CAPTURE START ==========\n", id);

//   uart_flush(uart_fd);
//   if (uart_fd2 >= 0)
//     uart_flush(uart_fd2);

//   uart_write_byte(uart_fd, uart_fd2, CMD_CAPTURE);
//   fprintf(stderr, "[CAM %d] CMD_CAPTURE sent — waiting ACK...\n", id);

//   uint8_t ack = 0;
//   if (uart_read_byte(uart_fd, &ack, ACK_POLLS, ACK_POLL_US) < 0 || ack != ACK_BYTE)
//   {
//     fprintf(stderr, "[CAM %d] ACK failed (got 0x%02X)\n", id, ack);
//     goto cleanup;
//   }
//   fprintf(stderr, "[CAM %d] ACK OK\n", id);

//   uint8_t sz[4] = {0};
//   if (uart_read_exact(id, uart_fd, sz, 4, SIZE_POLLS, SIZE_POLL_US) < 0)
//   {
//     fprintf(stderr, "[CAM %d] JPEG size read failed\n", id);
//     goto cleanup;
//   }

//   uint32_t img_size = (uint32_t)sz[0] | ((uint32_t)sz[1] << 8) | ((uint32_t)sz[2] << 16) | ((uint32_t)sz[3] << 24);

//   fprintf(stderr, "[CAM %d] JPEG size = %lu B\n", id, (unsigned long)img_size);

//   if (img_size == 0 || img_size > IMG_BUF_SIZE)
//   {
//     fprintf(stderr, "[CAM %d] Bad JPEG size — abort\n", id);
//     goto cleanup;
//   }

//   uint8_t ml[2] = {0};
//   if (uart_read_exact(id, uart_fd, ml, 2, SIZE_POLLS, SIZE_POLL_US) < 0)
//   {
//     fprintf(stderr, "[CAM %d] meta length read failed\n", id);
//     goto cleanup;
//   }

//   uint16_t meta_len = (uint16_t)ml[0] | ((uint16_t)ml[1] << 8);
//   fprintf(stderr, "[CAM %d] meta len  = %u B\n", id, meta_len);

//   if (meta_len == 0 || meta_len >= META_BUF_SIZE)
//   {
//     fprintf(stderr, "[CAM %d] meta length invalid (%u) — abort\n", id, meta_len);
//     goto cleanup;
//   }

//   memset(ctx->meta_buf, 0, META_BUF_SIZE);
//   if (uart_read_exact(id, uart_fd, (uint8_t *)ctx->meta_buf,
//                       (int)meta_len, SIZE_POLLS, SIZE_POLL_US) < 0)
//   {
//     fprintf(stderr, "[CAM %d] meta read failed\n", id);
//     goto cleanup;
//   }
//   fprintf(stderr, "[CAM %d] meta      = \"%s\"\n", id, ctx->meta_buf);

//   fprintf(stderr, "[CAM %d] waiting %lu ms before SPI CS...\n",
//           id, (unsigned long)(SPI_CS_DELAY_US / 1000));
//   usleep(SPI_CS_DELAY_US);

//   fprintf(stderr, "[CAM %d][SPI] reading %lu JPEG bytes (+ %u sync discarded)...\n",
//           id, (unsigned long)img_size, SPI_SYNC_BYTES);

//   memset(ctx->image_buf, 0, img_size);
//   spi_read_image(ctx, spi, img_size);

//   int hdr_ok = (ctx->image_buf[0] == 0xFF &&
//                 ctx->image_buf[1] == 0xD8 &&
//                 ctx->image_buf[2] == 0xFF);
//   int trl_ok = (img_size >= 2 &&
//                 ctx->image_buf[img_size - 2] == 0xFF &&
//                 ctx->image_buf[img_size - 1] == 0xD9);

//   if (hdr_ok)
//     fprintf(stderr, "[CAM %d] JPEG header OK  : FF D8 FF\n", id);
//   else
//     fprintf(stderr, "[CAM %d] WARN bad header : %02X %02X %02X\n", id,
//             ctx->image_buf[0], ctx->image_buf[1], ctx->image_buf[2]);

//   if (trl_ok)
//     fprintf(stderr, "[CAM %d] JPEG trailer OK : FF D9\n", id);
//   else
//     fprintf(stderr, "[CAM %d] WARN bad trailer: %02X %02X\n", id,
//             ctx->image_buf[img_size - 2], ctx->image_buf[img_size - 1]);

//   {
//     struct image_chunk_s mc;
//     memset(&mc, 0, sizeof(mc));
//     memcpy(mc.data, ctx->meta_buf, meta_len);
//     mc.len = meta_len;
//     mc.frame_id = (uint16_t)id;
//     mc.is_last = 0;
//     mc.is_meta = 1;
//     rb_push(cam_idx, &mc);
//     fprintf(stderr, "[CAM %d] meta chunk pushed\n", id);
//   }

//   uint32_t total = (img_size + CHUNK_SIZE - 1) / CHUNK_SIZE;
//   fprintf(stderr, "[CAM %d] pushing %lu JPEG chunks...\n", id, (unsigned long)total);

//   for (uint32_t ci = 0; ci < total; ci++)
//   {
//     uint32_t off = ci * CHUNK_SIZE;
//     uint32_t len = img_size - off;
//     if (len > CHUNK_SIZE)
//       len = CHUNK_SIZE;

//     struct image_chunk_s dc;
//     memset(&dc, 0, sizeof(dc));
//     memcpy(dc.data, &ctx->image_buf[off], len);
//     dc.len = (uint16_t)len;
//     dc.frame_id = (uint16_t)id;
//     dc.is_last = (ci == total - 1) ? 1 : 0;
//     dc.is_meta = 0;
//     rb_push(cam_idx, &dc);
//   }

//   fprintf(stderr, "[CAM %d] all %lu chunks pushed — DONE\n", id, (unsigned long)total);

// cleanup:
//   if (uart_fd >= 0)
//     close(uart_fd);
//   if (uart_fd2 >= 0)
//     close(uart_fd2);
//   return NULL;
// }

// void *ring_buffer_subscriber_task(void *arg)
// {
//   struct image_chunk_s chunk;

//   for (int cam = 0; cam < 2; cam++)
//   {
//     int byte_count = 0;
//     while (1)
//     {
//       pthread_mutex_lock(&g_rb_mutex);
//       int res = rb_read(cam, &chunk);
//       pthread_mutex_unlock(&g_rb_mutex);

//       if (res == 0)
//       {
//         if (chunk.is_meta)
//         {
//           fprintf(stderr, "\n[CAM %d META] %.*s\n\n", cam + 1, chunk.len, chunk.data);
//           fprintf(stderr, "[CAM %d FULL JPEG HEX]:\n", cam + 1);
//         }
//         else
//         {
//           for (uint16_t i = 0; i < chunk.len; i++)
//           {
//             fprintf(stderr, "%02X ", chunk.data[i]);
//             byte_count++;
//             if (byte_count % 16 == 0)
//             {
//               fprintf(stderr, "\n");
//             }
//           }

//           if (chunk.is_last)
//           {
//             fprintf(stderr, "\n\n");
//             fflush(stderr);
//             sem_post(&g_subscriber_done_sem);
//             break;
//           }
//         }
//       }
//       else
//       {
//         usleep(1000);
//       }
//     }
//   }

//   return NULL;
// }

// int camera_MSN2_main(int argc, char *argv[])
// {
//   fprintf(stderr, "\n================ DUAL CAMERA MSN2 START ================\n");

//   sem_init(&g_subscriber_done_sem, 0, 0);
//   rb_init();

//   pthread_t sub_thread;
//   pthread_create(&sub_thread, NULL, ring_buffer_subscriber_task, NULL);

//   camera_ctx_t cam1_ctx = {
//       .camera_id = 1,
//       .uart_dev = "/dev/ttyS2",
//       // .uart_dev2 = "/dev/ttyS4", /* Duplicates all Camera 1 TX data over UART 4 */
//       .uart_dev2 = "/dev/ttyS1", /* Duplicates all Camera 1 TX data over UART 4 */
//       .spi_bus = 3,
//       .image_buf = g_cam1_img_buf};

//   camera_ctx_t cam2_ctx = {
//       .camera_id = 2,
//       .uart_dev = "/dev/ttyS3",
//       .uart_dev2 = NULL, /* Single UART output */
//       .spi_bus = 4,
//       .image_buf = g_cam2_img_buf};

//   pthread_t thread1, thread2;

//   int ret1 = pthread_create(&thread1, NULL, camera_worker_thread, &cam1_ctx);
//   if (ret1 != 0)
//   {
//     fprintf(stderr, "[MAIN] Failed to spawn Camera 1 thread: %d\n", ret1);
//   }

//   int ret2 = pthread_create(&thread2, NULL, camera_worker_thread, &cam2_ctx);
//   if (ret2 != 0)
//   {
//     fprintf(stderr, "[MAIN] Failed to spawn Camera 2 thread: %d\n", ret2);
//   }

//   if (ret1 == 0)
//     pthread_join(thread1, NULL);
//   if (ret2 == 0)
//     pthread_join(thread2, NULL);
//   // fprintf(stderr, "\n================ DUAL CAMERA MSN2 DONE ================\n");
//   // 2. Wait for the subscriber task to finish dumping all hex data from ring buffer
//   // Wait for both camera dumps to complete:
//   sem_wait(&g_subscriber_done_sem); /* Wait for Camera 1 ring buffer dump */
//   sem_wait(&g_subscriber_done_sem); /* Wait for Camera 2 ring buffer dump */
//                                     // 3. Print DONE banner strictly after subscriber output finishes
//   pthread_join(sub_thread, NULL);

//   fprintf(stderr, "\n================ DUAL CAMERA MSN2 DONE ================\n");

//   sem_destroy(&g_subscriber_done_sem);
//   return 0;
// }

// #include <nuttx/config.h>
// #include <stdio.h>
// #include <stdint.h>
// #include <stdlib.h>
// #include <string.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <errno.h>
// #include <termios.h>
// #include <pthread.h>
// #include <nuttx/spi/spi.h>
// #include "ring_buffer.h"
// #include <semaphore.h>

// /* Forward declaration for NuttX STM32 SPI initialization */
// struct spi_dev_s;
// extern struct spi_dev_s *stm32_spibus_initialize(int bus);

// /* SPI and Communication Constants */
// #define SPI_FREQ 4000000
// #define SPI_MODE SPIDEV_MODE0
// #define CMD_HANDSHAKE 0x01
// #define CMD_CAPTURE 0x02
// #define ACK_BYTE 0xAA

// /* Buffer and Chunk Sizes */
// #define IMG_BUF_SIZE (16000u)
// #define SPI_XFER_SIZE CHUNK_SIZE
// #define SPI_SYNC_BYTES (1024u)
// #define META_BUF_SIZE (128u)

// /* Timeout and Polling Constants */
// #define HANDSHAKE_TRIES 5
// #define HANDSHAKE_POLLS 50
// #define ACK_POLLS 300
// #define ACK_POLL_US 10000
// #define SIZE_POLLS 50
// #define SIZE_POLL_US 10000
// #define SPI_CS_DELAY_US 25000u

// /* Mutex to protect concurrent writes to the ring buffer */
// static pthread_mutex_t g_rb_mutex = PTHREAD_MUTEX_INITIALIZER;

// /* Context structure passed to each camera's worker thread */
// typedef struct
// {
//   int camera_id;
//   const char *uart_dev;
//   const char *uart_dev2; /* Secondary UART interface (e.g. /dev/ttyS4) */
//   int spi_bus;

//   uint8_t *image_buf;
//   uint8_t spi_rx[SPI_XFER_SIZE];
//   uint8_t spi_tx[SPI_XFER_SIZE];
//   char meta_buf[META_BUF_SIZE];
// } camera_ctx_t;

// /* Safely pushes an image chunk into the shared ring buffer */
// static void rb_push(int cam_index, const struct image_chunk_s *c)
// {
//   while (1)
//   {
//     pthread_mutex_lock(&g_rb_mutex);
//     int res = rb_write(cam_index, c);
//     pthread_mutex_unlock(&g_rb_mutex);

//     if (res == 0) {
//       break; /* Successfully written */
//     }
//     usleep(500); /* Buffer full, wait and retry */
//   }
// }

// /* Transmits a byte to primary UART and optional secondary UART */
// static void uart_write_byte(int fd1, int fd2, uint8_t v)
// {
//   if (fd1 >= 0) write(fd1, &v, 1);
//   if (fd2 >= 0) write(fd2, &v, 1);
// }

// /* Reads a single byte from UART with retries and microsecond delays */
// static int uart_read_byte(int fd, uint8_t *v, int retries, int delay_us)
// {
//   for (int t = 0; t < retries; t++)
//   {
//     if (read(fd, v, 1) == 1) return 0;
//     if (delay_us > 0) usleep(delay_us);
//   }
//   return -1;
// }

// /* Reads an exact number of bytes from UART, failing if it times out */
// static int uart_read_exact(int id, int fd, uint8_t *buf, int len, int retries, int delay_us)
// {
//   for (int i = 0; i < len; i++)
//   {
//     if (uart_read_byte(fd, &buf[i], retries, delay_us) < 0)
//     {
//       fprintf(stderr, "[CAM %d] uart_read_exact timeout at byte %d/%d\n", id, i, len);
//       return -1;
//     }
//   }
//   return 0;
// }

// /* Flushes any stale data sitting in the UART RX buffer */
// static void uart_flush(int fd)
// {
//   if (fd < 0) return;
//   uint8_t d;
//   while (read(fd, &d, 1) == 1);
//   tcflush(fd, TCIFLUSH);
// }

// /* Configures UART port for 115200 baud, 8N1, non-blocking */
// static void uart_configure(int id, int fd)
// {
//   struct termios t;
//   tcgetattr(fd, &t);
//   cfsetispeed(&t, B115200);
//   cfsetospeed(&t, B115200);
//   t.c_cflag = CS8 | CREAD | CLOCAL;
//   t.c_iflag = 0;
//   t.c_oflag = 0;
//   t.c_lflag = 0;
//   t.c_cc[VMIN] = 0;
//   t.c_cc[VTIME] = 0;
//   tcsetattr(fd, TCSANOW, &t);
//   fprintf(stderr, "[CAM %d][UART] Configured 115200 8N1 non-blocking\n", id);
// }

// /* Performs the initial handshake sequence with the camera module */
// static int uart_handshake(int id, int fd1, int fd2)
// {
//   uint8_t rx;
//   fprintf(stderr, "[CAM %d][UART] handshake start\n", id);

//   for (int attempt = 0; attempt < HANDSHAKE_TRIES; attempt++)
//   {
//     uart_flush(fd1);
//     if (fd2 >= 0) uart_flush(fd2);

//     uart_write_byte(fd1, fd2, CMD_HANDSHAKE);
//     fprintf(stderr, "[CAM %d] TX handshake attempt %d\n", id, attempt + 1);

//     for (int p = 0; p < HANDSHAKE_POLLS; p++)
//     {
//       if (uart_read_byte(fd1, &rx, 1, 0) == 0 && rx == ACK_BYTE)
//       {
//         uart_flush(fd1);
//         if (fd2 >= 0) uart_flush(fd2);
//         fprintf(stderr, "[CAM %d][UART] HANDSHAKE OK\n", id);
//         return 0;
//       }
//       usleep(100000);
//     }
//   }
//   fprintf(stderr, "[CAM %d][UART] HANDSHAKE FAILED\n", id);
//   return -1;
// }

// /* Reads the actual JPEG payload over SPI into the context's image buffer */
// static int spi_read_image(camera_ctx_t *ctx, struct spi_dev_s *spi_dev, uint32_t img_size)
// {
//   uint32_t remaining;
//   uint32_t offset;

//   memset(ctx->spi_tx, 0x00, SPI_XFER_SIZE);

//   /* Lock and configure SPI bus */
//   SPI_LOCK(spi_dev, true);
//   SPI_SETMODE(spi_dev, SPI_MODE);
//   SPI_SETBITS(spi_dev, 8);
//   SPI_SETFREQUENCY(spi_dev, SPI_FREQ);
//   SPI_SELECT(spi_dev, 0, true);

//   /* Discard sync bytes sent by the camera before actual image data */
//   remaining = SPI_SYNC_BYTES;
//   while (remaining > 0)
//   {
//     uint32_t xfer = (remaining < SPI_XFER_SIZE) ? remaining : SPI_XFER_SIZE;
//     memset(ctx->spi_rx, 0, SPI_XFER_SIZE);
//     SPI_EXCHANGE(spi_dev, ctx->spi_tx, ctx->spi_rx, xfer);
//     remaining -= xfer;
//   }
//   fprintf(stderr, "[CAM %d][SPI] %u sync bytes discarded\n", ctx->camera_id, SPI_SYNC_BYTES);

//   /* Read the actual image data in chunks of SPI_XFER_SIZE */
//   remaining = img_size;
//   offset = 0;
//   while (remaining > 0)
//   {
//     uint32_t xfer = (remaining < SPI_XFER_SIZE) ? remaining : SPI_XFER_SIZE;
//     memset(ctx->spi_rx, 0, SPI_XFER_SIZE);
//     SPI_EXCHANGE(spi_dev, ctx->spi_tx, ctx->spi_rx, xfer);
//     memcpy(&ctx->image_buf[offset], ctx->spi_rx, xfer);
//     offset += xfer;
//     remaining -= xfer;
//   }

//   /* Release SPI bus */
//   SPI_SELECT(spi_dev, 0, false);
//   SPI_LOCK(spi_dev, false);

//   return 0;
// }

// static uint8_t g_cam1_img_buf[IMG_BUF_SIZE];
// static uint8_t g_cam2_img_buf[IMG_BUF_SIZE];

// /* The main thread function executed for each camera */
// static void *camera_worker_thread(void *arg)
// {
//   camera_ctx_t *ctx = (camera_ctx_t *)arg;
//   int id = ctx->camera_id;
//   int cam_idx = id - 1; /* 0-based array index for ring buffer */

//   fprintf(stderr, "\n[CAM %d] Worker thread started\n", id);

//   /* 1. Initialize Primary UART */
//   int uart_fd = open(ctx->uart_dev, O_RDWR | O_NOCTTY | O_NONBLOCK);
//   if (uart_fd < 0) {
//     fprintf(stderr, "[CAM %d] UART open failed\n", id);
//     return NULL;
//   }
//   uart_configure(id, uart_fd);
//   uart_flush(uart_fd);

//   /* 2. Initialize Secondary UART (Optional) */
//   int uart_fd2 = -1;
//   if (ctx->uart_dev2 != NULL) {
//     uart_fd2 = open(ctx->uart_dev2, O_RDWR | O_NOCTTY | O_NONBLOCK);
//     if (uart_fd2 >= 0) {
//       uart_configure(id, uart_fd2);
//       uart_flush(uart_fd2);
//     }
//   }

//   /* 3. Initialize SPI Bus */
//   struct spi_dev_s *spi = stm32_spibus_initialize(ctx->spi_bus);
//   if (!spi) goto cleanup;

//   /* 4. Handshake with Camera */
//   if (uart_handshake(id, uart_fd, uart_fd2) < 0) goto cleanup;

//   fprintf(stderr, "\n[CAM %d] ========== CAPTURE START ==========\n", id);

//   /* 5. Request Capture */
//   uart_write_byte(uart_fd, uart_fd2, CMD_CAPTURE);
//   uint8_t ack = 0;
//   if (uart_read_byte(uart_fd, &ack, ACK_POLLS, ACK_POLL_US) < 0 || ack != ACK_BYTE) goto cleanup;

//   /* 6. Read JPEG Size Metadata */
//   uint8_t sz[4] = {0};
//   if (uart_read_exact(id, uart_fd, sz, 4, SIZE_POLLS, SIZE_POLL_US) < 0) goto cleanup;
//   uint32_t img_size = (uint32_t)sz[0] | ((uint32_t)sz[1] << 8) | ((uint32_t)sz[2] << 16) | ((uint32_t)sz[3] << 24);

//   if (img_size == 0 || img_size > IMG_BUF_SIZE) goto cleanup;

//   /* 7. Read Custom Metadata Length and Data */
//   uint8_t ml[2] = {0};
//   if (uart_read_exact(id, uart_fd, ml, 2, SIZE_POLLS, SIZE_POLL_US) < 0) goto cleanup;
//   uint16_t meta_len = (uint16_t)ml[0] | ((uint16_t)ml[1] << 8);

//   memset(ctx->meta_buf, 0, META_BUF_SIZE);
//   if (uart_read_exact(id, uart_fd, (uint8_t *)ctx->meta_buf, (int)meta_len, SIZE_POLLS, SIZE_POLL_US) < 0) goto cleanup;

//   /* 8. Read Image Data via SPI */
//   usleep(SPI_CS_DELAY_US);
//   memset(ctx->image_buf, 0, img_size);
//   spi_read_image(ctx, spi, img_size);

//   /* 9. Push Metadata to Ring Buffer */
//   struct image_chunk_s mc;
//   memset(&mc, 0, sizeof(mc));
//   memcpy(mc.data, ctx->meta_buf, meta_len);
//   mc.len = meta_len;
//   mc.frame_id = (uint16_t)id;
//   mc.is_last = 0;
//   mc.is_meta = 1;
//   rb_push(cam_idx, &mc);

//   /* 10. Push Image Data to Ring Buffer in chunks */
//   uint32_t total = (img_size + CHUNK_SIZE - 1) / CHUNK_SIZE;
//   for (uint32_t ci = 0; ci < total; ci++)
//   {
//     uint32_t off = ci * CHUNK_SIZE;
//     uint32_t len = img_size - off;
//     if (len > CHUNK_SIZE) len = CHUNK_SIZE;

//     struct image_chunk_s dc;
//     memset(&dc, 0, sizeof(dc));
//     memcpy(dc.data, &ctx->image_buf[off], len);
//     dc.len = (uint16_t)len;
//     dc.frame_id = (uint16_t)id;
//     dc.is_last = (ci == total - 1) ? 1 : 0; /* Flag the final chunk */
//     dc.is_meta = 0;
//     rb_push(cam_idx, &dc);
//   }

// cleanup:
//   if (uart_fd >= 0) close(uart_fd);
//   if (uart_fd2 >= 0) close(uart_fd2);
//   return NULL;
// }

// int camera_MSN2_main(int argc, char *argv[])
// {
//   fprintf(stderr, "\n================ DUAL CAMERA MSN2 START ================\n");

//   /* Initialize the shared ring buffer system */
//   rb_init();

//   /* 
//    * [FIX APPLIED]: Removed `pthread_t sub_thread` and `pthread_join(sub_thread, NULL)` 
//    * to eliminate undefined behavior and terminal locking. 
//    */

//   camera_ctx_t cam1_ctx = {
//       .camera_id = 1,
//       .uart_dev = "/dev/ttyS2",
//       .uart_dev2 = NULL, 
//       .spi_bus = 3,
//       .image_buf = g_cam1_img_buf};

//   camera_ctx_t cam2_ctx = {
//       .camera_id = 2,
//       .uart_dev = "/dev/ttyS3",
//       .uart_dev2 = NULL,
//       .spi_bus = 4,
//       .image_buf = g_cam2_img_buf};

//   pthread_t thread1, thread2;

//   /* Spawn threads to handle each camera concurrently */
//   int ret1 = pthread_create(&thread1, NULL, camera_worker_thread, &cam1_ctx);
//   int ret2 = pthread_create(&thread2, NULL, camera_worker_thread, &cam2_ctx);

//   /* Wait for both cameras to finish capturing and writing to the ring buffer */
//   if (ret1 == 0) pthread_join(thread1, NULL);
//   if (ret2 == 0) pthread_join(thread2, NULL);

//   fprintf(stderr, "\n================ DUAL CAMERA MSN2 DONE ================\n");

//   return 0; /* Exits cleanly back to NSH prompt */
// }
// #include <nuttx/config.h>
// #include <stdio.h>
// #include <stdint.h>
// #include <stdlib.h>
// #include <string.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <errno.h>
// #include <termios.h>
// #include <pthread.h>
// #include <semaphore.h>

// #include <nuttx/arch.h>
// #include <nuttx/spi/spi.h>
// #include "ring_buffer.h"

// struct spi_dev_s;
// extern struct spi_dev_s *stm32_spibus_initialize(int bus);

// static sem_t g_subscriber_done_sem;

// #define SPI_FREQ 4000000
// #define SPI_MODE SPIDEV_MODE0

// #define CMD_HANDSHAKE 0x01
// #define CMD_CAPTURE 0x02
// #define ACK_BYTE 0xAA

// #define IMG_BUF_SIZE (16000u)
// #define SPI_XFER_SIZE CHUNK_SIZE
// #define SPI_SYNC_BYTES (1024u)
// #define META_BUF_SIZE (128u)

// #define HANDSHAKE_TRIES 5
// #define HANDSHAKE_POLLS 50
// #define ACK_POLLS 300
// #define ACK_POLL_US 10000
// #define SIZE_POLLS 50
// #define SIZE_POLL_US 10000

// #define SPI_CS_DELAY_US 25000u

// static pthread_mutex_t g_rb_mutex = PTHREAD_MUTEX_INITIALIZER;

// typedef struct
// {
//   int camera_id;
//   const char *uart_dev;
//   const char *uart_dev2;
//   int spi_bus;

//   uint8_t *image_buf;
//   uint8_t spi_rx[SPI_XFER_SIZE];
//   uint8_t spi_tx[SPI_XFER_SIZE];
//   char meta_buf[META_BUF_SIZE];
// } camera_ctx_t;

// static void rb_push(int cam_index, const struct image_chunk_s *c)
// {
//   while (1)
//   {
//     pthread_mutex_lock(&g_rb_mutex);
//     int res = rb_write(cam_index, c);
//     pthread_mutex_unlock(&g_rb_mutex);

//     if (res == 0)
//     {
//       break;
//     }
//     usleep(500);
//   }
// }

// static void uart_write_byte(int fd1, int fd2, uint8_t v)
// {
//   if (fd1 >= 0)
//   {
//     write(fd1, &v, 1);
//   }
//   if (fd2 >= 0)
//   {
//     write(fd2, &v, 1);
//   }
// }

// static int uart_read_byte(int fd, uint8_t *v, int retries, int delay_us)
// {
//   for (int t = 0; t < retries; t++)
//   {
//     if (read(fd, v, 1) == 1)
//       return 0;
//     if (delay_us > 0)
//       usleep(delay_us);
//   }
//   return -1;
// }

// static int uart_read_exact(int id, int fd, uint8_t *buf, int len,
//                            int retries, int delay_us)
// {
//   for (int i = 0; i < len; i++)
//   {
//     if (uart_read_byte(fd, &buf[i], retries, delay_us) < 0)
//     {
//       fprintf(stderr, "[CAM %d] uart_read_exact timeout at byte %d/%d\n", id, i, len);
//       return -1;
//     }
//   }
//   return 0;
// }

// static void uart_flush(int fd)
// {
//   if (fd < 0)
//     return;
//   uint8_t d;
//   while (read(fd, &d, 1) == 1)
//     ;
//   tcflush(fd, TCIFLUSH);
// }

// static void uart_configure(int id, int fd)
// {
//   struct termios t;
//   tcgetattr(fd, &t);
//   cfsetispeed(&t, B115200);
//   cfsetospeed(&t, B115200);
//   t.c_cflag = CS8 | CREAD | CLOCAL;
//   t.c_iflag = 0;
//   t.c_oflag = 0;
//   t.c_lflag = 0;
//   t.c_cc[VMIN] = 0;
//   t.c_cc[VTIME] = 0;
//   tcsetattr(fd, TCSANOW, &t);
//   fprintf(stderr, "[CAM %d][UART] Configured 115200 8N1 non-blocking\n", id);
// }

// static int uart_handshake(int id, int fd1, int fd2)
// {
//   uint8_t rx;

//   fprintf(stderr, "[CAM %d][UART] handshake start\n", id);

//   for (int attempt = 0; attempt < HANDSHAKE_TRIES; attempt++)
//   {
//     uart_flush(fd1);
//     if (fd2 >= 0)
//       uart_flush(fd2);

//     uart_write_byte(fd1, fd2, CMD_HANDSHAKE);
//     fprintf(stderr, "[CAM %d] TX handshake attempt %d\n", id, attempt + 1);

//     for (int p = 0; p < HANDSHAKE_POLLS; p++)
//     {
//       if (uart_read_byte(fd1, &rx, 1, 0) == 0 && rx == ACK_BYTE)
//       {
//         uart_flush(fd1);
//         if (fd2 >= 0)
//           uart_flush(fd2);
//         fprintf(stderr, "[CAM %d][UART] HANDSHAKE OK\n", id);
//         return 0;
//       }
//       usleep(100000);
//     }
//   }

//   fprintf(stderr, "[CAM %d][UART] HANDSHAKE FAILED\n", id);
//   return -1;
// }

// static int spi_read_image(camera_ctx_t *ctx, struct spi_dev_s *spi_dev, uint32_t img_size)
// {
//   uint32_t remaining;
//   uint32_t offset;
//   uint8_t dummy_rx[64];

//   memset(ctx->spi_tx, 0x00, SPI_XFER_SIZE);

//   SPI_LOCK(spi_dev, true);
//   SPI_SETMODE(spi_dev, SPI_MODE);
//   SPI_SETBITS(spi_dev, 8);
//   SPI_SETFREQUENCY(spi_dev, SPI_FREQ);
//   SPI_SELECT(spi_dev, 0, true);

//   /* 1. Sync Phase: Clock out dummy sync bytes into local memory without polluting ctx->image_buf */
//   remaining = SPI_SYNC_BYTES;
//   while (remaining > 0)
//   {
//     uint32_t xfer = (remaining < sizeof(dummy_rx)) ? remaining : sizeof(dummy_rx);
//     SPI_EXCHANGE(spi_dev, ctx->spi_tx, dummy_rx, xfer);
//     remaining -= xfer;
//   }
//   fprintf(stderr, "[CAM %d][SPI] %u sync bytes discarded\n", ctx->camera_id, SPI_SYNC_BYTES);

//   /* 2. Payload Phase: Transfer in small chunks with microsecond pacing delay to prevent FIFO underrun at 4MHz */
//   remaining = img_size;
//   offset = 0;
//   while (remaining > 0)
//   {
//     uint32_t chunk_max = 128;
//     uint32_t xfer = (remaining < chunk_max) ? remaining : chunk_max;

//     memset(ctx->spi_rx, 0, SPI_XFER_SIZE);

//     /* Microsecond delay allows camera MCU to refill its hardware SPI TX buffer */
//     up_udelay(15);

//     SPI_EXCHANGE(spi_dev, ctx->spi_tx, ctx->spi_rx, xfer);
//     memcpy(&ctx->image_buf[offset], ctx->spi_rx, xfer);
//     offset += xfer;
//     remaining -= xfer;
//   }

//   SPI_SELECT(spi_dev, 0, false);
//   SPI_LOCK(spi_dev, false);

//   return 0;
// }

// static uint8_t g_cam1_img_buf[IMG_BUF_SIZE];
// static uint8_t g_cam2_img_buf[IMG_BUF_SIZE];

// static void *camera_worker_thread(void *arg)
// {
//   camera_ctx_t *ctx = (camera_ctx_t *)arg;
//   int id = ctx->camera_id;
//   int cam_idx = id - 1;

//   fprintf(stderr, "\n[CAM %d] Worker thread started\n", id);

//   int uart_fd = open(ctx->uart_dev, O_RDWR | O_NOCTTY | O_NONBLOCK);
//   if (uart_fd < 0)
//   {
//     fprintf(stderr, "[CAM %d] UART open failed (%s): %s\n", id, ctx->uart_dev, strerror(errno));
//     return NULL;
//   }
//   uart_configure(id, uart_fd);
//   uart_flush(uart_fd);

//   int uart_fd2 = -1;
//   // if (ctx->uart_dev2 != NULL)
//   // {
//   //   uart_fd2 = open(ctx->uart_dev2, O_RDWR | O_NOCTTY | O_NONBLOCK);
//   //   if (uart_fd2 >= 0)
//   //   {
//   //     uart_configure(id, uart_fd2);
//   //     uart_flush(uart_fd2);

//   //     const char *msg = "UART4 TEST TRANSMIT OK\r\n";
//   //     write(uart_fd2, msg, strlen(msg));
//   //     fprintf(stderr, "[CAM %d] Sent test string to secondary UART (%s)\n", id, ctx->uart_dev2);
//   //   }
//   //   else
//   //   {
//   //     fprintf(stderr, "[CAM %d] Secondary UART open failed (%s): %s\n", id, ctx->uart_dev2, strerror(errno));
//   //   }
//   // }

//   struct spi_dev_s *spi = stm32_spibus_initialize(ctx->spi_bus);
//   if (!spi)
//   {
//     fprintf(stderr, "[CAM %d] SPI init failed (bus %d)\n", id, ctx->spi_bus);
//     goto cleanup;
//   }
//   fprintf(stderr, "[CAM %d] SPI%d ready\n", id, ctx->spi_bus);

//   if (uart_handshake(id, uart_fd, uart_fd2) < 0)
//   {
//     goto cleanup;
//   }

//   fprintf(stderr, "\n[CAM %d] ========== CAPTURE START ==========\n", id);

//   uart_flush(uart_fd);
//   if (uart_fd2 >= 0)
//     uart_flush(uart_fd2);

//   uart_write_byte(uart_fd, uart_fd2, CMD_CAPTURE);
//   fprintf(stderr, "[CAM %d] CMD_CAPTURE sent — waiting ACK...\n", id);

//   uint8_t ack = 0;
//   if (uart_read_byte(uart_fd, &ack, ACK_POLLS, ACK_POLL_US) < 0 || ack != ACK_BYTE)
//   {
//     fprintf(stderr, "[CAM %d] ACK failed (got 0x%02X)\n", id, ack);
//     goto cleanup;
//   }
//   fprintf(stderr, "[CAM %d] ACK OK\n", id);

//   uint8_t sz[4] = {0};
//   if (uart_read_exact(id, uart_fd, sz, 4, SIZE_POLLS, SIZE_POLL_US) < 0)
//   {
//     fprintf(stderr, "[CAM %d] JPEG size read failed\n", id);
//     goto cleanup;
//   }

//   uint32_t img_size = (uint32_t)sz[0] | ((uint32_t)sz[1] << 8) | ((uint32_t)sz[2] << 16) | ((uint32_t)sz[3] << 24);

//   fprintf(stderr, "[CAM %d] JPEG size = %lu B\n", id, (unsigned long)img_size);

//   if (img_size == 0 || img_size > IMG_BUF_SIZE)
//   {
//     fprintf(stderr, "[CAM %d] Bad JPEG size — abort\n", id);
//     goto cleanup;
//   }

//   uint8_t ml[2] = {0};
//   if (uart_read_exact(id, uart_fd, ml, 2, SIZE_POLLS, SIZE_POLL_US) < 0)
//   {
//     fprintf(stderr, "[CAM %d] meta length read failed\n", id);
//     goto cleanup;
//   }

//   uint16_t meta_len = (uint16_t)ml[0] | ((uint16_t)ml[1] << 8);
//   fprintf(stderr, "[CAM %d] meta len   = %u B\n", id, meta_len);

//   if (meta_len == 0 || meta_len >= META_BUF_SIZE)
//   {
//     fprintf(stderr, "[CAM %d] meta length invalid (%u) — abort\n", id, meta_len);
//     goto cleanup;
//   }

//   memset(ctx->meta_buf, 0, META_BUF_SIZE);
//   if (uart_read_exact(id, uart_fd, (uint8_t *)ctx->meta_buf,
//                         (int)meta_len, SIZE_POLLS, SIZE_POLL_US) < 0)
//   {
//     fprintf(stderr, "[CAM %d] meta read failed\n", id);
//     goto cleanup;
//   }
//   fprintf(stderr, "[CAM %d] meta       = \"%s\"\n", id, ctx->meta_buf);

//   fprintf(stderr, "[CAM %d] waiting %lu ms before SPI CS...\n",
//           id, (unsigned long)(SPI_CS_DELAY_US / 1000));
//   usleep(SPI_CS_DELAY_US);

//   fprintf(stderr, "[CAM %d][SPI] reading %lu JPEG bytes (+ %u sync discarded)...\n",
//           id, (unsigned long)img_size, SPI_SYNC_BYTES);

//   memset(ctx->image_buf, 0, img_size);
//   spi_read_image(ctx, spi, img_size);

//   int hdr_ok = (ctx->image_buf[0] == 0xFF &&
//                 ctx->image_buf[1] == 0xD8 &&
//                 ctx->image_buf[2] == 0xFF);
//   int trl_ok = (img_size >= 2 &&
//                 ctx->image_buf[img_size - 2] == 0xFF &&
//                 ctx->image_buf[img_size - 1] == 0xD9);

//   if (hdr_ok)
//     fprintf(stderr, "[CAM %d] JPEG header OK  : FF D8 FF\n", id);
//   else
//     fprintf(stderr, "[CAM %d] WARN bad header : %02X %02X %02X\n", id,
//             ctx->image_buf[0], ctx->image_buf[1], ctx->image_buf[2]);

//   if (trl_ok)
//     fprintf(stderr, "[CAM %d] JPEG trailer OK : FF D9\n", id);
//   else
//     fprintf(stderr, "[CAM %d] WARN bad trailer: %02X %02X\n", id,
//             ctx->image_buf[img_size - 2], ctx->image_buf[img_size - 1]);

//   {
//     struct image_chunk_s mc;
//     memset(&mc, 0, sizeof(mc));
//     memcpy(mc.data, ctx->meta_buf, meta_len);
//     mc.len = meta_len;
//     mc.frame_id = (uint16_t)id;
//     mc.is_last = 0;
//     mc.is_meta = 1;
//     rb_push(cam_idx, &mc);
//     fprintf(stderr, "[CAM %d] meta chunk pushed\n", id);
//   }

//   uint32_t total = (img_size + CHUNK_SIZE - 1) / CHUNK_SIZE;
//   fprintf(stderr, "[CAM %d] pushing %lu JPEG chunks...\n", id, (unsigned long)total);

//   for (uint32_t ci = 0; ci < total; ci++)
//   {
//     uint32_t off = ci * CHUNK_SIZE;
//     uint32_t len = img_size - off;
//     if (len > CHUNK_SIZE)
//       len = CHUNK_SIZE;

//     struct image_chunk_s dc;
//     memset(&dc, 0, sizeof(dc));
//     memcpy(dc.data, &ctx->image_buf[off], len);
//     dc.len = (uint16_t)len;
//     dc.frame_id = (uint16_t)id;
//     dc.is_last = (ci == total - 1) ? 1 : 0;
//     dc.is_meta = 0;
//     rb_push(cam_idx, &dc);
//   }

//   fprintf(stderr, "[CAM %d] all %lu chunks pushed — DONE\n", id, (unsigned long)total);

// cleanup:
//   if (uart_fd >= 0)
//     close(uart_fd);
//   if (uart_fd2 >= 0)
//     close(uart_fd2);
//   return NULL;
// }

// void *ring_buffer_subscriber_task(void *arg)
// {
//   struct image_chunk_s chunk;

//   for (int cam = 0; cam < 2; cam++)
//   {
//     int byte_count = 0;
//     while (1)
//     {
//       pthread_mutex_lock(&g_rb_mutex);
//       int res = rb_read(cam, &chunk);
//       pthread_mutex_unlock(&g_rb_mutex);

//       if (res == 0)
//       {
//         if (chunk.is_meta)
//         {
//           fprintf(stderr, "\n[CAM %d META] %.*s\n\n", cam + 1, chunk.len, chunk.data);
//           fprintf(stderr, "[CAM %d FULL JPEG HEX]:\n", cam + 1);
//         }
//         else
//         {
//           for (uint16_t i = 0; i < chunk.len; i++)
//           {
//             fprintf(stderr, "%02X ", chunk.data[i]);
//             byte_count++;
//             if (byte_count % 16 == 0)
//             {
//               fprintf(stderr, "\n");
//             }
//           }

//           if (chunk.is_last)
//           {
//             fprintf(stderr, "\n\n");
//             fflush(stderr);
//             sem_post(&g_subscriber_done_sem);
//             break;
//           }
//         }
//       }
//       else
//       {
//         usleep(1000);
//       }
//     }
//   }
//   return NULL;
// }

// int camera_MSN2_main(int argc, char *argv[])
// {
//   fprintf(stderr, "\n================ DUAL CAMERA MSN2 START ================\n");

//   sem_init(&g_subscriber_done_sem, 0, 0);
//   rb_init();

//   pthread_t sub_thread;
//   pthread_create(&sub_thread, NULL, ring_buffer_subscriber_task, NULL);

//   camera_ctx_t cam1_ctx = {
//       .camera_id = 1,
//       .uart_dev = "/dev/ttyS2",
//       .uart_dev2 = NULL,
//       .spi_bus = 3,
//       .image_buf = g_cam1_img_buf};

//   camera_ctx_t cam2_ctx = {
//       .camera_id = 2,
//       .uart_dev = "/dev/ttyS3",
//       .uart_dev2 = NULL,
//       .spi_bus = 4,
//       .image_buf = g_cam2_img_buf};

//   pthread_t thread1, thread2;

//   pthread_attr_t attr;
//   pthread_attr_init(&attr);
//   pthread_attr_setstacksize(&attr, 4096);

//   int ret1 = pthread_create(&thread1, &attr, camera_worker_thread, &cam1_ctx);
//   if (ret1 != 0)
//   {
//     fprintf(stderr, "[MAIN] Failed to spawn Camera 1 thread: %d\n", ret1);
//   }

//   int ret2 = pthread_create(&thread2, &attr, camera_worker_thread, &cam2_ctx);
//   if (ret2 != 0)
//   {
//     fprintf(stderr, "[MAIN] Failed to spawn Camera 2 thread: %d\n", ret2);
//   }

//   pthread_attr_destroy(&attr);

//   if (ret1 == 0)
//     pthread_join(thread1, NULL);
//   if (ret2 == 0)
//     pthread_join(thread2, NULL);

//   sem_wait(&g_subscriber_done_sem);
//   sem_wait(&g_subscriber_done_sem);

//   pthread_join(sub_thread, NULL);

//   fprintf(stderr, "\n================ DUAL CAMERA MSN2 DONE ================\n");

//   sem_destroy(&g_subscriber_done_sem);
//   return 0;
// } the code above is the latest working code 99999999'
#include <nuttx/config.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <pthread.h>
#include <poll.h>
#include <nuttx/arch.h>
#include "ring_buffer.h"
#include <arch/board/board.h>
#include "stm32_gpio.h"

extern int stm32_configgpio(uint32_t cfgset);
extern void stm32_gpiowrite(uint32_t pinset, bool value);
extern bool stm32_gpioread(uint32_t pinset);

#define CMD_HANDSHAKE 0x01
#define CMD_CAPTURE   0x02
#define ACK_BYTE      0xAA

#define IMG_BUF_SIZE  (16000u)
#define META_BUF_SIZE (128u)

#define HANDSHAKE_TRIES 5
#define HANDSHAKE_POLLS 20
#define ACK_POLLS       300
#define ACK_POLL_US     10000
#define SIZE_POLLS      300
#define SIZE_POLL_US    10000

typedef struct
{
  int camera_id;
  const char *uart_dev;
  uint8_t *image_buf;
  char meta_buf[META_BUF_SIZE];
  bool capture_ok;
} camera_ctx_t;

static void cam_log(const char *fmt, ...)
{
  va_list ap;
  pthread_mutex_lock(&g_console_mutex);
  va_start(ap, fmt);
  vfprintf(stderr, fmt, ap);
  va_end(ap);
  fflush(stderr);
  pthread_mutex_unlock(&g_console_mutex);
}

static void rb_push(int cam_index, const struct image_chunk_s *c)
{
  while (1)
    {
      pthread_mutex_lock(&g_rb_mutex);
      int res = rb_write(cam_index, c);
      pthread_mutex_unlock(&g_rb_mutex);

      if (res == 0)
        {
          break;
        }
      usleep(500);
    }
}

static void uart_write_byte(int fd, uint8_t v)
{
  if (fd >= 0)
    {
      write(fd, &v, 1);
    }
}

static int uart_read_byte(int fd, uint8_t *v, int retries, int delay_us)
{
  for (int t = 0; t < retries; t++)
    {
      if (read(fd, v, 1) == 1)
        {
          return 0;
        }
      if (delay_us > 0)
        {
          usleep(delay_us);
        }
    }
  return -1;
}

static int uart_read_exact(int id, int fd, uint8_t *buf, int len,
                           int retries, int delay_us)
{
  for (int i = 0; i < len; i++)
    {
      if (uart_read_byte(fd, &buf[i], retries, delay_us) < 0)
        {
          cam_log("[CAM %d] uart_read_exact timeout at byte %d/%d\n",
                  id, i, len);
          return -1;
        }
    }
  return 0;
}

static int uart_read_image_payload(int id, int fd, uint8_t *buf,
                                   uint32_t size, int timeout_ms)
{
  uint32_t total = 0;
  struct pollfd pfd;

  pfd.fd     = fd;
  pfd.events = POLLIN;

  while (total < size)
    {
      pfd.revents = 0;
      int pret = poll(&pfd, 1, timeout_ms);
      if (pret > 0 && (pfd.revents & POLLIN))
        {
          ssize_t n = read(fd, buf + total, size - total);
          if (n > 0)
            {
              total += (uint32_t)n;
            }
        }
      else if (pret == 0)
        {
          cam_log("[CAM %d] UART payload timeout at byte %lu/%lu\n",
                  id, (unsigned long)total, (unsigned long)size);
          return -1;
        }
      else if (errno != EINTR)
        {
          return -1;
        }
    }
  return 0;
}

static void uart_flush(int fd)
{
  if (fd < 0)
    {
      return;
    }
  uint8_t d;
  while (read(fd, &d, 1) == 1)
    ;
  tcflush(fd, TCIFLUSH);
}

static void uart_configure(int id, int fd)
{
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
  cam_log("[CAM %d][UART] Configured 115200 8N1 non-blocking\n", id);
}

static int uart_handshake(int id, int fd)
{
  uint8_t rx;

  /* Flush ONLY once before starting handshake attempts */
  uart_flush(fd);

  for (int attempt = 0; attempt < HANDSHAKE_TRIES; attempt++)
    {
      uart_write_byte(fd, CMD_HANDSHAKE);
      cam_log("[CAM %d] TX handshake attempt %d\n", id, attempt + 1);

      for (int p = 0; p < HANDSHAKE_POLLS; p++)
        {
          if (uart_read_byte(fd, &rx, 1, 0) == 0 && rx == ACK_BYTE)
            {
              uart_flush(fd);
              cam_log("[CAM %d][UART] HANDSHAKE OK\n", id);
              return 0;
            }
          usleep(100000); /* 100ms * 20 = 2.0s per attempt */
        }
    }

  cam_log("[CAM %d][UART] HANDSHAKE FAILED\n", id);
  return -1;
}

static uint8_t g_cam1_img_buf[IMG_BUF_SIZE];
static uint8_t g_cam2_img_buf[IMG_BUF_SIZE];

static void *camera_worker_thread(void *arg)
{
  camera_ctx_t *ctx = (camera_ctx_t *)arg;
  int id            = ctx->camera_id;
  int cam_idx       = id - 1;
  ctx->capture_ok   = false;

  int uart_fd = open(ctx->uart_dev, O_RDWR | O_NOCTTY | O_NONBLOCK);
  if (uart_fd < 0)
    {
      cam_log("[CAM %d] UART open failed (%s): %s\n",
              id, ctx->uart_dev, strerror(errno));
      return NULL;
    }
  uart_configure(id, uart_fd);
  uart_flush(uart_fd);

  if (uart_handshake(id, uart_fd) < 0)
    {
      goto cleanup;
    }

  uart_flush(uart_fd);
  uart_write_byte(uart_fd, CMD_CAPTURE);
  cam_log("[CAM %d] CMD_CAPTURE sent — waiting ACK...\n", id);

  uint8_t ack = 0;
  int got_ack = 0;
  for (int t = 0; t < ACK_POLLS; t++)
    {
      if (uart_read_byte(uart_fd, &ack, 1, 0) == 0)
        {
          if (ack == ACK_BYTE)
            {
              got_ack = 1;
              break;
            }
        }
      usleep(ACK_POLL_US);
    }
  if (!got_ack)
    {
      cam_log("[CAM %d] ACK timeout (last byte 0x%02X)\n", id, ack);
      goto cleanup;
    }
  cam_log("[CAM %d] ACK OK\n", id);

  uint8_t sz[4] = {0};
  if (uart_read_exact(id, uart_fd, sz, 4, SIZE_POLLS, SIZE_POLL_US) < 0)
    {
      goto cleanup;
    }

  uint32_t img_size = (uint32_t)sz[0] |
                      ((uint32_t)sz[1] << 8) |
                      ((uint32_t)sz[2] << 16) |
                      ((uint32_t)sz[3] << 24);

  cam_log("[CAM %d] JPEG size = %lu B\n", id, (unsigned long)img_size);
  if (img_size == 0 || img_size > IMG_BUF_SIZE)
    {
      goto cleanup;
    }

  uint8_t ml[2] = {0};
  if (uart_read_exact(id, uart_fd, ml, 2, SIZE_POLLS, SIZE_POLL_US) < 0)
    {
      goto cleanup;
    }

  uint16_t meta_len = (uint16_t)ml[0] | ((uint16_t)ml[1] << 8);
  if (meta_len == 0 || meta_len >= META_BUF_SIZE)
    {
      goto cleanup;
    }

  memset(ctx->meta_buf, 0, META_BUF_SIZE);
  if (uart_read_exact(id, uart_fd, (uint8_t *)ctx->meta_buf,
                      (int)meta_len, SIZE_POLLS, SIZE_POLL_US) < 0)
    {
      goto cleanup;
    }
  cam_log("[CAM %d] meta = \"%s\"\n", id, ctx->meta_buf);

  memset(ctx->image_buf, 0, img_size);
  if (uart_read_image_payload(id, uart_fd, ctx->image_buf, img_size, 3000) < 0)
    {
      goto cleanup;
    }

  cam_log("[CAM %d] JPEG header: %02X %02X %02X | trailer: %02X %02X\n",
          id, ctx->image_buf[0], ctx->image_buf[1], ctx->image_buf[2],
          ctx->image_buf[img_size - 2], ctx->image_buf[img_size - 1]);

  /* Push metadata chunk into ring buffer */
  struct image_chunk_s mc;
  memset(&mc, 0, sizeof(mc));
  memcpy(mc.data, ctx->meta_buf, meta_len);
  mc.len      = meta_len;
  mc.frame_id = (uint16_t)id;
  mc.is_last  = 0;
  mc.is_meta  = 1;
  rb_push(cam_idx, &mc);

  /* Push all JPEG payload chunks into ring buffer */
  uint32_t total = (img_size + CHUNK_SIZE - 1) / CHUNK_SIZE;
  for (uint32_t ci = 0; ci < total; ci++)
    {
      uint32_t off = ci * CHUNK_SIZE;
      uint32_t len = img_size - off;
      if (len > CHUNK_SIZE)
        {
          len = CHUNK_SIZE;
        }

      struct image_chunk_s dc;
      memset(&dc, 0, sizeof(dc));
      memcpy(dc.data, &ctx->image_buf[off], len);
      dc.len      = (uint16_t)len;
      dc.frame_id = (uint16_t)id;
      dc.is_last  = (ci == total - 1) ? 1 : 0;
      dc.is_meta  = 0;
      rb_push(cam_idx, &dc);
    }

  ctx->capture_ok = true;
  cam_log("[CAM %d] Stored %lu bytes in ring buffer — READY\n",
          id, (unsigned long)img_size);

cleanup:
  if (uart_fd >= 0)
    {
      close(uart_fd);
    }
  return NULL;
}

int camera_MSN2_main(int argc, char *argv[])
{
  cam_log("\n================ DUAL CAMERA MSN2 START ================\n");

  // if (stm32_configgpio(GPIO_5V_OCP_EN) < 0)
  //   {
  //     return -1;
  //   }

  // // /* Clean 500ms power-off reset for both OpenMV modules */
  // stm32_gpiowrite(GPIO_5V_OCP_EN, false);
  // usleep(500000);
  // stm32_gpiowrite(GPIO_5V_OCP_EN, true);
  // usleep(50000);

  // for (int sec = 6; sec > 0; sec--)
  //   {
  //     cam_log("[5V POWER] Starting handshake in %d s...\n", sec);
  //     sleep(1);
  //   }

  camera_ctx_t cam1_ctx = {
    .camera_id  = 1,
    .uart_dev   = "/dev/ttyS1",
    .image_buf  = g_cam1_img_buf,
    .capture_ok = false
  };

  camera_ctx_t cam2_ctx = {
    .camera_id  = 2,
    .uart_dev   = "/dev/ttyS4",
    .image_buf  = g_cam2_img_buf,
    .capture_ok = false
  };

  pthread_t thread1, thread2;
  pthread_attr_t attr;
  pthread_attr_init(&attr);
  pthread_attr_setstacksize(&attr, 4096);

  /* Spawn BOTH threads at T=6s so neither OpenMV module idles out;
   * 8192-byte RX buffers + poll() prevent any UART overrun.
   */
  int ret1 = pthread_create(&thread1, &attr, camera_worker_thread, &cam1_ctx);
  int ret2 = pthread_create(&thread2, &attr, camera_worker_thread, &cam2_ctx);
  pthread_attr_destroy(&attr);

  if (ret1 == 0)
    {
      pthread_join(thread1, NULL);
    }
  else
    {
      cam_log("[MAIN] Failed to spawn Camera 1 thread: %d\n", ret1);
    }

  if (ret2 == 0)
    {
      pthread_join(thread2, NULL);
    }
  else
    {
      cam_log("[MAIN] Failed to spawn Camera 2 thread: %d\n", ret2);
    }

  /* Give Hello subscriber time to finish printing CAM 1 and CAM 2 hex dumps */
  sleep(10);

  cam_log("\n================ DUAL CAMERA MSN2 DONE ================\n");
  return 0;
}
// #include <nuttx/config.h>
// #include <stdio.h>
// #include <stdint.h>
// #include <stdlib.h>
// #include <string.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <errno.h>
// #include <termios.h>
// #include <pthread.h>

// #include <nuttx/spi/spi.h>

// struct spi_dev_s;
// extern struct spi_dev_s *stm32_spibus_initialize(int bus);

// #include "ring_buffer.h"
// #include <semaphore.h>

// // static sem_t g_subscriber_done_sem;

// #define SPI_FREQ 4000000
// #define SPI_MODE SPIDEV_MODE0

// #define CMD_HANDSHAKE 0x01
// #define CMD_CAPTURE 0x02
// #define ACK_BYTE 0xAA

// #define IMG_BUF_SIZE (16000u)
// #define SPI_XFER_SIZE CHUNK_SIZE
// #define SPI_SYNC_BYTES (1024u)
// #define META_BUF_SIZE (128u)

// #define HANDSHAKE_TRIES 5
// #define HANDSHAKE_POLLS 50
// #define ACK_POLLS 300
// #define ACK_POLL_US 10000
// #define SIZE_POLLS 50
// #define SIZE_POLL_US 10000

// #define SPI_CS_DELAY_US 25000u

// static pthread_mutex_t g_rb_mutex = PTHREAD_MUTEX_INITIALIZER;

// typedef struct
// {
//   int camera_id;
//   const char *uart_dev;
//   const char *uart_dev2; /* Secondary UART interface (e.g. /dev/ttyS4) */
//   int spi_bus;

//   uint8_t *image_buf;
//   uint8_t spi_rx[SPI_XFER_SIZE];
//   uint8_t spi_tx[SPI_XFER_SIZE];
//   char meta_buf[META_BUF_SIZE];
// } camera_ctx_t;

// static void rb_push(int cam_index, const struct image_chunk_s *c)
// {
//   while (1)
//   {
//     pthread_mutex_lock(&g_rb_mutex);
//     int res = rb_write(cam_index, c);
//     pthread_mutex_unlock(&g_rb_mutex);

//     if (res == 0)
//     {
//       break;
//     }
//     usleep(500);
//   }
// }

// /* Transmits byte to primary UART and optional secondary UART */
// static void uart_write_byte(int fd1, int fd2, uint8_t v)
// {
//   if (fd1 >= 0)
//   {
//     write(fd1, &v, 1);
//   }
//   if (fd2 >= 0)
//   {
//     write(fd2, &v, 1);
//   }
// }

// static int uart_read_byte(int fd, uint8_t *v, int retries, int delay_us)
// {
//   for (int t = 0; t < retries; t++)
//   {
//     if (read(fd, v, 1) == 1)
//       return 0;
//     if (delay_us > 0)
//       usleep(delay_us);
//   }
//   return -1;
// }

// static int uart_read_exact(int id, int fd, uint8_t *buf, int len,
//                            int retries, int delay_us)
// {
//   for (int i = 0; i < len; i++)
//   {
//     if (uart_read_byte(fd, &buf[i], retries, delay_us) < 0)
//     {
//       fprintf(stderr, "[CAM %d] uart_read_exact timeout at byte %d/%d\n", id, i, len);
//       return -1;
//     }
//   }
//   return 0;
// }

// static void uart_flush(int fd)
// {
//   if (fd < 0)
//     return;
//   uint8_t d;
//   while (read(fd, &d, 1) == 1)
//     ;
//   tcflush(fd, TCIFLUSH);
// }

// static void uart_configure(int id, int fd)
// {
//   struct termios t;
//   tcgetattr(fd, &t);
//   cfsetispeed(&t, B115200);
//   cfsetospeed(&t, B115200);
//   t.c_cflag = CS8 | CREAD | CLOCAL;
//   t.c_iflag = 0;
//   t.c_oflag = 0;
//   t.c_lflag = 0;
//   t.c_cc[VMIN] = 0;
//   t.c_cc[VTIME] = 0;
//   tcsetattr(fd, TCSANOW, &t);
//   fprintf(stderr, "[CAM %d][UART] Configured 115200 8N1 non-blocking\n", id);
// }

// static int uart_handshake(int id, int fd1, int fd2)
// {
//   uint8_t rx;

//   fprintf(stderr, "[CAM %d][UART] handshake start\n", id);

//   for (int attempt = 0; attempt < HANDSHAKE_TRIES; attempt++)
//   {
//     uart_flush(fd1);
//     if (fd2 >= 0)
//       uart_flush(fd2);

//     uart_write_byte(fd1, fd2, CMD_HANDSHAKE);
//     fprintf(stderr, "[CAM %d] TX handshake attempt %d\n", id, attempt + 1);

//     for (int p = 0; p < HANDSHAKE_POLLS; p++)
//     {
//       if (uart_read_byte(fd1, &rx, 1, 0) == 0 && rx == ACK_BYTE)
//       {
//         uart_flush(fd1);
//         if (fd2 >= 0)
//           uart_flush(fd2);
//         fprintf(stderr, "[CAM %d][UART] HANDSHAKE OK\n", id);
//         return 0;
//       }
//       usleep(100000);
//     }
//   }

//   fprintf(stderr, "[CAM %d][UART] HANDSHAKE FAILED\n", id);
//   return -1;
// }

// static int spi_read_image(camera_ctx_t *ctx, struct spi_dev_s *spi_dev, uint32_t img_size)
// {
//   uint32_t remaining;
//   uint32_t offset;

//   memset(ctx->spi_tx, 0x00, SPI_XFER_SIZE);

//   SPI_LOCK(spi_dev, true);
//   SPI_SETMODE(spi_dev, SPI_MODE);
//   SPI_SETBITS(spi_dev, 8);
//   SPI_SETFREQUENCY(spi_dev, SPI_FREQ);
//   SPI_SELECT(spi_dev, 0, true);

//   remaining = SPI_SYNC_BYTES;
//   while (remaining > 0)
//   {
//     uint32_t xfer = (remaining < SPI_XFER_SIZE) ? remaining : SPI_XFER_SIZE;
//     memset(ctx->spi_rx, 0, SPI_XFER_SIZE);
//     SPI_EXCHANGE(spi_dev, ctx->spi_tx, ctx->spi_rx, xfer);
//     remaining -= xfer;
//   }
//   fprintf(stderr, "[CAM %d][SPI] %u sync bytes discarded\n", ctx->camera_id, SPI_SYNC_BYTES);

//   remaining = img_size;
//   offset = 0;
//   while (remaining > 0)
//   {
//     uint32_t xfer = (remaining < SPI_XFER_SIZE) ? remaining : SPI_XFER_SIZE;
//     memset(ctx->spi_rx, 0, SPI_XFER_SIZE);
//     SPI_EXCHANGE(spi_dev, ctx->spi_tx, ctx->spi_rx, xfer);
//     memcpy(&ctx->image_buf[offset], ctx->spi_rx, xfer);
//     offset += xfer;
//     remaining -= xfer;
//   }

//   SPI_SELECT(spi_dev, 0, false);
//   SPI_LOCK(spi_dev, false);

//   return 0;
// }

// static uint8_t g_cam1_img_buf[IMG_BUF_SIZE];
// static uint8_t g_cam2_img_buf[IMG_BUF_SIZE];

// static void *camera_worker_thread(void *arg)
// {
//   camera_ctx_t *ctx = (camera_ctx_t *)arg;
//   int id = ctx->camera_id;
//   int cam_idx = id - 1; /* 0-based array index for ring buffer */

//   fprintf(stderr, "\n[CAM %d] Worker thread started\n", id);

//   int uart_fd = open(ctx->uart_dev, O_RDWR | O_NOCTTY | O_NONBLOCK);
//   if (uart_fd < 0)
//   {
//     fprintf(stderr, "[CAM %d] UART open failed (%s): %s\n", id, ctx->uart_dev, strerror(errno));
//     return NULL;
//   }
//   uart_configure(id, uart_fd);
//   uart_flush(uart_fd);

//   int uart_fd2 = -1;
//   if (ctx->uart_dev2 != NULL)
//   {
//     uart_fd2 = open(ctx->uart_dev2, O_RDWR | O_NOCTTY | O_NONBLOCK);
//     if (uart_fd2 >= 0)
//     {
//       uart_configure(id, uart_fd2);
//       uart_flush(uart_fd2);

//       /* --- Direct transmission test to UART4 --- */
//       const char *msg = "UART4 TEST TRANSMIT OK\r\n";
//       write(uart_fd2, msg, strlen(msg));
//       fprintf(stderr, "[CAM %d] Sent test string to secondary UART (%s)\n", id, ctx->uart_dev2);
//     }
//     else
//     {
//       fprintf(stderr, "[CAM %d] Secondary UART open failed (%s): %s\n", id, ctx->uart_dev2, strerror(errno));
//     }
//   }

//   struct spi_dev_s *spi = stm32_spibus_initialize(ctx->spi_bus);
//   if (!spi)
//   {
//     fprintf(stderr, "[CAM %d] SPI init failed (bus %d)\n", id, ctx->spi_bus);
//     goto cleanup;
//   }
//   fprintf(stderr, "[CAM %d] SPI%d ready\n", id, ctx->spi_bus);

//   if (uart_handshake(id, uart_fd, uart_fd2) < 0)
//   {
//     goto cleanup;
//   }

//   fprintf(stderr, "\n[CAM %d] ========== CAPTURE START ==========\n", id);

//   uart_flush(uart_fd);
//   if (uart_fd2 >= 0)
//     uart_flush(uart_fd2);

//   uart_write_byte(uart_fd, uart_fd2, CMD_CAPTURE);
//   fprintf(stderr, "[CAM %d] CMD_CAPTURE sent — waiting ACK...\n", id);

//   uint8_t ack = 0;
//   if (uart_read_byte(uart_fd, &ack, ACK_POLLS, ACK_POLL_US) < 0 || ack != ACK_BYTE)
//   {
//     fprintf(stderr, "[CAM %d] ACK failed (got 0x%02X)\n", id, ack);
//     goto cleanup;
//   }
//   fprintf(stderr, "[CAM %d] ACK OK\n", id);

//   uint8_t sz[4] = {0};
//   if (uart_read_exact(id, uart_fd, sz, 4, SIZE_POLLS, SIZE_POLL_US) < 0)
//   {
//     fprintf(stderr, "[CAM %d] JPEG size read failed\n", id);
//     goto cleanup;
//   }

//   uint32_t img_size = (uint32_t)sz[0] | ((uint32_t)sz[1] << 8) | ((uint32_t)sz[2] << 16) | ((uint32_t)sz[3] << 24);

//   fprintf(stderr, "[CAM %d] JPEG size = %lu B\n", id, (unsigned long)img_size);

//   if (img_size == 0 || img_size > IMG_BUF_SIZE)
//   {
//     fprintf(stderr, "[CAM %d] Bad JPEG size — abort\n", id);
//     goto cleanup;
//   }

//   uint8_t ml[2] = {0};
//   if (uart_read_exact(id, uart_fd, ml, 2, SIZE_POLLS, SIZE_POLL_US) < 0)
//   {
//     fprintf(stderr, "[CAM %d] meta length read failed\n", id);
//     goto cleanup;
//   }

//   uint16_t meta_len = (uint16_t)ml[0] | ((uint16_t)ml[1] << 8);
//   fprintf(stderr, "[CAM %d] meta len  = %u B\n", id, meta_len);

//   if (meta_len == 0 || meta_len >= META_BUF_SIZE)
//   {
//     fprintf(stderr, "[CAM %d] meta length invalid (%u) — abort\n", id, meta_len);
//     goto cleanup;
//   }

//   memset(ctx->meta_buf, 0, META_BUF_SIZE);
//   if (uart_read_exact(id, uart_fd, (uint8_t *)ctx->meta_buf,
//                       (int)meta_len, SIZE_POLLS, SIZE_POLL_US) < 0)
//   {
//     fprintf(stderr, "[CAM %d] meta read failed\n", id);
//     goto cleanup;
//   }
//   fprintf(stderr, "[CAM %d] meta      = \"%s\"\n", id, ctx->meta_buf);

//   fprintf(stderr, "[CAM %d] waiting %lu ms before SPI CS...\n",
//           id, (unsigned long)(SPI_CS_DELAY_US / 1000));
//   usleep(SPI_CS_DELAY_US);

//   fprintf(stderr, "[CAM %d][SPI] reading %lu JPEG bytes (+ %u sync discarded)...\n",
//           id, (unsigned long)img_size, SPI_SYNC_BYTES);

//   memset(ctx->image_buf, 0, img_size);
//   spi_read_image(ctx, spi, img_size);

//   int hdr_ok = (ctx->image_buf[0] == 0xFF &&
//                 ctx->image_buf[1] == 0xD8 &&
//                 ctx->image_buf[2] == 0xFF);
//   int trl_ok = (img_size >= 2 &&
//                 ctx->image_buf[img_size - 2] == 0xFF &&
//                 ctx->image_buf[img_size - 1] == 0xD9);

//   if (hdr_ok)
//     fprintf(stderr, "[CAM %d] JPEG header OK  : FF D8 FF\n", id);
//   else
//     fprintf(stderr, "[CAM %d] WARN bad header : %02X %02X %02X\n", id,
//             ctx->image_buf[0], ctx->image_buf[1], ctx->image_buf[2]);

//   if (trl_ok)
//     fprintf(stderr, "[CAM %d] JPEG trailer OK : FF D9\n", id);
//   else
//     fprintf(stderr, "[CAM %d] WARN bad trailer: %02X %02X\n", id,
//             ctx->image_buf[img_size - 2], ctx->image_buf[img_size - 1]);

//   {
//     struct image_chunk_s mc;
//     memset(&mc, 0, sizeof(mc));
//     memcpy(mc.data, ctx->meta_buf, meta_len);
//     mc.len = meta_len;
//     mc.frame_id = (uint16_t)id;
//     mc.is_last = 0;
//     mc.is_meta = 1;
//     rb_push(cam_idx, &mc);
//     fprintf(stderr, "[CAM %d] meta chunk pushed\n", id);
//   }

//   uint32_t total = (img_size + CHUNK_SIZE - 1) / CHUNK_SIZE;
//   fprintf(stderr, "[CAM %d] pushing %lu JPEG chunks...\n", id, (unsigned long)total);

//   for (uint32_t ci = 0; ci < total; ci++)
//   {
//     uint32_t off = ci * CHUNK_SIZE;
//     uint32_t len = img_size - off;
//     if (len > CHUNK_SIZE)
//       len = CHUNK_SIZE;

//     struct image_chunk_s dc;
//     memset(&dc, 0, sizeof(dc));
//     memcpy(dc.data, &ctx->image_buf[off], len);
//     dc.len = (uint16_t)len;
//     dc.frame_id = (uint16_t)id;
//     dc.is_last = (ci == total - 1) ? 1 : 0;
//     dc.is_meta = 0;
//     rb_push(cam_idx, &dc);
//   }

//   fprintf(stderr, "[CAM %d] all %lu chunks pushed — DONE\n", id, (unsigned long)total);

// cleanup:
//   if (uart_fd >= 0)
//     close(uart_fd);
//   if (uart_fd2 >= 0)
//     close(uart_fd2);
//   return NULL;
// }

// // void *ring_buffer_subscriber_task(void *arg)
// // {
// //   struct image_chunk_s chunk;

// //   /* Open UART4 exclusively for streaming image data */
// //   int uart4_fd = open("/dev/ttyS1", O_RDWR | O_NOCTTY);
// //   if (uart4_fd >= 0)
// //   {
// //     struct termios t;
// //     tcgetattr(uart4_fd, &t);
// //     cfsetispeed(&t, B115200);
// //     cfsetospeed(&t, B115200);
// //     t.c_cflag = CS8 | CREAD | CLOCAL;
// //     t.c_iflag = 0;
// //     t.c_oflag = 0;
// //     t.c_lflag = 0;
// //     tcsetattr(uart4_fd, TCSANOW, &t);
// //     fprintf(stderr, "[SUBSCRIBER] UART4 initialized on /dev/ttyS1\n");
// //   }
// //   else
// //   {
// //     fprintf(stderr, "[SUBSCRIBER ERROR] Failed to open /dev/ttyS1\n");
// //   }

// //   for (int cam = 0; cam < 2; cam++)
// //   {
// //     uint32_t total_bytes_sent = 0;
// //     fprintf(stderr, "[CAM %d] Starting image reception...\n", cam + 1);

// //     while (1)
// //     {
// //       pthread_mutex_lock(&g_rb_mutex);
// //       int res = rb_read(cam, &chunk);
// //       pthread_mutex_unlock(&g_rb_mutex);

// //       if (res == 0)
// //       {
// //         if (chunk.is_meta)
// //         {
// //           /* Print lightweight status to UART2 */
// //           fprintf(stderr, "[CAM %d META] %.*s\n", cam + 1, chunk.len, chunk.data);

// //           /* Forward metadata payload to UART4 */
// //           if (uart4_fd >= 0)
// //           {
// //             write(uart4_fd, chunk.data, chunk.len);
// //           }
// //         }
// //         else
// //         {
// //           /* Send raw chunk directly to UART4 without blocking UART2 */
// //           if (uart4_fd >= 0)
// //           {
// //             ssize_t written = 0;
// //             while (written < chunk.len)
// //             {
// //               ssize_t ret = write(uart4_fd, &chunk.data[written], chunk.len - written);
// //               if (ret > 0)
// //               {
// //                 written += ret;
// //               }
// //               else
// //               {
// //                 usleep(500);
// //               }
// //             }
// //             total_bytes_sent += written;
// //           }

// //           /* Check for end of image frame */
// //           if (chunk.is_last)
// //           {
// //             fprintf(stderr, "[CAM %d] Frame complete! Total %lu bytes sent to UART4.\n",
// //                     cam + 1, (unsigned long)total_bytes_sent);
            
// //             sem_post(&g_subscriber_done_sem);
// //             break;
// //           }
// //         }
// //       }
// //       else
// //       {
// //         usleep(1000); /* Yield CPU when ring buffer is empty */
// //       }
// //     }
// //   }

// //   if (uart4_fd >= 0)
// //   {
// //     close(uart4_fd);
// //   }

// //   return NULL;
// // }
// int camera_MSN2_main(int argc, char *argv[])
// {
//   fprintf(stderr, "\n================ DUAL CAMERA MSN2 START ================\n");

//   // sem_init(&g_subscriber_done_sem, 0, 0);
//   rb_init();

//   pthread_t sub_thread;
//   // pthread_create(&sub_thread, NULL, ring_buffer_subscriber_task, NULL);

//   camera_ctx_t cam1_ctx = {
//       .camera_id = 1,
//       .uart_dev = "/dev/ttyS2",
//       .uart_dev2 = NULL, /* Update to your actual UART4 device path */
//       .spi_bus = 3,
//       .image_buf = g_cam1_img_buf};

//   camera_ctx_t cam2_ctx = {
//       .camera_id = 2,
//       .uart_dev = "/dev/ttyS3",
//       .uart_dev2 = NULL,
//       .spi_bus = 4,
//       .image_buf = g_cam2_img_buf};

//   pthread_t thread1, thread2;

//   int ret1 = pthread_create(&thread1, NULL, camera_worker_thread, &cam1_ctx);
//   if (ret1 != 0)
//   {
//     fprintf(stderr, "[MAIN] Failed to spawn Camera 1 thread: %d\n", ret1);
//   }

//   int ret2 = pthread_create(&thread2, NULL, camera_worker_thread, &cam2_ctx);
//   if (ret2 != 0)
//   {
//     fprintf(stderr, "[MAIN] Failed to spawn Camera 2 thread: %d\n", ret2);
//   }

//   if (ret1 == 0)
//     pthread_join(thread1, NULL);
//   if (ret2 == 0)
//     pthread_join(thread2, NULL);

//   // sem_wait(&g_subscriber_done_sem); /* Wait for Camera 1 ring buffer dump */
//   // sem_wait(&g_subscriber_done_sem); /* Wait for Camera 2 ring buffer dump */

//   pthread_join(sub_thread, NULL);

//   fprintf(stderr, "\n================ DUAL CAMERA MSN2 DONE ================\n");

//   // sem_destroy(&g_subscriber_done_sem);
//   return 0;
// }
/* See LICENSE for license details. */
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <Imlib2.h>

#define MIN(a, b)	((a) < (b) ? (a) : (b))
#define MAX(a, b)	((a) < (b) ? (b) : (a))
/* a color with ten bits per channel, so that three sums fit in one */
#define RGB(r, g, b)	((uint32_t)(r) << 20 | (g) << 10 | (b))
#define PERCENT(sum)	(((sum) * 100 / (left - kept) + 127) / 255)

/* whether no channel of the two colors differs by more than n */
static int
alike(uint32_t a, uint32_t b, int n)
{
	uint32_t top = RGB(512, 512, 512), max = top + RGB(n, n, n);

	return ((max + a - b) & (max + b - a) & top) == top;
}

/*
 * st-sixel file cols rows: print a picture as sixels, shrunk to fit the cells.
 *
 * Sixels come in bands six pixels high, one color after the other. The usual
 * encoders choose 256 colors for the whole picture and dither to hide it, which
 * looks like grain. But st draws with a color as soon as it is set, so setting the same one
 * over and over gives every band as many as it needs.
 */
int
main(int argc, char *argv[])
{
	struct { uint32_t c; short x, bit; } *px;
	struct winsize ws;
	uint32_t *data, c;
	char *band;
	int w, h, maxw, maxh, x, y, i, n, left, kept, end, run, r, g, b, a;

	if (argc != 4 || ioctl(open("/dev/tty", O_RDONLY), TIOCGWINSZ, &ws) < 0)
		return 1;
	imlib_context_set_image(imlib_load_image_immediately(argv[1]));
	if (!imlib_context_get_image())
		return 1;

	x = w = imlib_image_get_width();
	y = h = imlib_image_get_height();
	maxw = atoi(argv[2]) * (ws.ws_xpixel / ws.ws_col);
	maxh = atoi(argv[3]) * (ws.ws_ypixel / ws.ws_row);
	if (w > maxw)
		h = MAX(h * maxw / w, 1), w = maxw;
	if (h > maxh)
		w = MAX(w * maxh / h, 1), h = maxh;
	imlib_context_set_image(imlib_create_cropped_scaled_image(0, 0, x, y, w, h));
	data = imlib_image_get_data_for_reading_only();
	px = malloc(w * 6 * sizeof(*px));
	band = calloc(w, 1);

	printf("\033Pq\"1;1;%d;%d", w, h);
	for (y = 0; y < h; y += 6, putchar('-')) {
		/* the pixels left to draw, without the transparent ones */
		for (left = x = 0; x < w; x++)
			for (i = 0; i < 6 && y + i < h; i++) {
				c = data[(y + i) * w + x];
				if (!(a = c >> 24))
					continue;
				px[left].x = x;
				px[left].bit = 1 << i;
				px[left++].c = RGB((c >> 16 & 255) * a / 255,
						(c >> 8 & 255) * a / 255, (c & 255) * a / 255);
			}
		/*
		 * Draw the first one and those like it in their average color, until
		 * none are left. The more colors a band has, the less alike they need
		 * to be: banding only shows where there are few.
		 */
		for (n = 0; left; n++, left = kept) {
			c = px[0].c;
			for (i = kept = end = r = g = b = 0; i < left; i++) {
				if (!alike(px[i].c, c, MIN(1 + n / 32, 4))) {
					px[kept++] = px[i];
					continue;
				}
				r += px[i].c >> 20;
				g += px[i].c >> 10 & 255;
				b += px[i].c & 255;
				band[px[i].x] |= px[i].bit;
				end = px[i].x + 1;
			}
			printf("#0;2;%d;%d;%d", PERCENT(r), PERCENT(g), PERCENT(b));
			for (x = 0; x < end; x += run) {
				for (run = 1; x + run < end && band[x + run] == band[x]; run++);
				if (run > 3)
					printf("!%d", run);
				else
					run = 1;
				putchar('?' + band[x]);
			}
			memset(band, 0, end);
			putchar('$');
		}
	}
	printf("\033\\");
	return 0;
}

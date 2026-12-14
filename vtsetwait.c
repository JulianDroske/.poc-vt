#include "stdio.h"

#include "unistd.h"
#include "fcntl.h"

#include "sys/ioctl.h"
#include "linux/vt.h"

#define CON 4

int main(void) {
	int fd = open("/dev/tty0", O_RDWR | O_CLOEXEC);
	if (fd < 0) { perror("open"); return 1; }
	struct vt_setactivate act = { .console = CON };
	if (ioctl(fd, VT_SETACTIVATE, &act)) { perror("ioctl_vt_setact"); return 1; }
	if (ioctl(fd, VT_WAITACTIVE, CON)) { perror("ioctl_vt_wait"); return 1; }
	close(fd);
	return 0;
}

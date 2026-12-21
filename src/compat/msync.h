/* SPDX-License-Identifier: MPL-2.0 */
/* Included first in every core file of the original NBT's module build
 * (QNX_CPU=x86). libretro-common's memmap.c, which upstream builds with its
 * VFS, flushes memory with msync() on every CPU but ARM; the module runtime's
 * sys/mman.h has no msync (no file mappings). Nothing in PicoDrive calls
 * memsync(), and x86 keeps its instruction cache coherent: msync succeeds
 * without doing anything, as on anonymous memory. */
#ifndef NF_PICODRIVE_MSYNC_H
#define NF_PICODRIVE_MSYNC_H

#include <stddef.h>

#ifndef MS_SYNC
#define MS_ASYNC 1
#define MS_INVALIDATE 2
#define MS_SYNC 4
static inline int msync(void* addr, size_t len, int flags) {
  (void)addr;
  (void)len;
  (void)flags;
  return 0;
}
#endif

#endif

/* libmd API of RIPEMD-160 as Apple's libSystem exports it; the SDK has no header. BSD-2-Clause. */
#ifndef _PEAROS_RIPEMD_H_
#define _PEAROS_RIPEMD_H_
#include <sys/types.h>
#include <stdint.h>
typedef struct RIPEMD160state_st { uint32_t A, B, C, D, E, Nl, Nh, data[16]; unsigned int num; } RIPEMD160_CTX;
__BEGIN_DECLS
void RIPEMD160_Init(RIPEMD160_CTX *);
void RIPEMD160_Update(RIPEMD160_CTX *, const void *, size_t);
void RIPEMD160_Final(unsigned char *, RIPEMD160_CTX *);
char *RIPEMD160_End(RIPEMD160_CTX *, char *);
char *RIPEMD160_Data(const void *, unsigned int, char *);
char *RIPEMD160_File(const char *, char *);
__END_DECLS
#endif

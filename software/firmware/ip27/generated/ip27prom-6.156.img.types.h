/* Generated from the facts of this image by promkit publish. Edit the facts, not this file. */
/* Types for the prototypes and data of the IP27 and IO6 PROM 6.156 routines.
 *
 * Scalar widths follow the Linux IP27 port and the 64-bit calling convention these images use. Structures are
 * declared without fields: no layout has been checked field by field against the instructions. */

typedef signed char CHAR;
typedef unsigned char UCHAR;
typedef short SHORT;
typedef unsigned short USHORT;
typedef int LONG;
typedef unsigned int ULONG;

typedef unsigned char u_char;
typedef unsigned char uchar_t;
typedef unsigned short u_short;
typedef unsigned long size_t;
typedef unsigned long long __uint64_t;
typedef unsigned long long __psunsigned_t;

/* Node numbers are 16-bit signed values. */
typedef signed short nasid_t;
typedef signed short cnodeid_t;
typedef unsigned int vertex_hdl_t;

struct component;
typedef struct component COMPONENT;
struct lboard_s;
typedef struct lboard_s lboard_t;
struct klinfo_s;
typedef struct klinfo_s klinfo_t;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;

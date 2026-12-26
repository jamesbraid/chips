/* Generated from the facts of this image by promkit publish. Edit the facts, not this file. */
/* Types for the prototypes and data of the O2 PROM 4.18 routines.
 *
 * Names follow the ARC specification 1.2 (its firmware interface chapter) and C. The ARC structures are declared
 * without fields: no routine of this image has had a layout checked field by field against the instructions yet. */

typedef signed char CHAR;
typedef unsigned char UCHAR;
typedef short SHORT;
typedef unsigned short USHORT;
typedef int LONG;
typedef unsigned int ULONG;

/* ARC enumerations, passed and returned as 32-bit values. */
typedef ULONG OPENMODE;
typedef ULONG SEEKMODE;
typedef ULONG MOUNTOPERATION;
typedef ULONG CONFIGTYPE;
typedef ULONG MEMORYTYPE;

struct _COMPONENT;
typedef struct _COMPONENT COMPONENT;
struct _MEMORYDESCRIPTOR;
typedef struct _MEMORYDESCRIPTOR MEMORYDESCRIPTOR;
struct _TIMEINFO;
typedef struct _TIMEINFO TIMEINFO;
struct _DIRECTORYENTRY;
typedef struct _DIRECTORYENTRY DIRECTORYENTRY;
struct _FILEINFORMATION;
typedef struct _FILEINFORMATION FILEINFORMATION;
struct _SYSTEMID;
typedef struct _SYSTEMID SYSTEMID;
typedef unsigned int undefined4;

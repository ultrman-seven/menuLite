#ifndef ADC9D8F9_C29B_4623_8407_8DE33F28F7F6
#define ADC9D8F9_C29B_4623_8407_8DE33F28F7F6

#define _Extern_C_Start \
    extern "C"          \
    {

#define _Extern_C_End }

#ifdef __cplusplus
_Extern_C_Start
#endif

#ifdef __C51__
    typedef unsigned char uint8_t;
typedef unsigned int uint16_t;
typedef unsigned long long uint32_t;

typedef signed char int8_t;
typedef signed int int16_t;
typedef signed long long int32_t;
typedef void (*menuKeyTriggeredCbk_t)(uint8_t, void *) reentrant;
// typedef (*menuApi_print_t)(char *str, uint8_t strLen, uint8_t isFocus) reentrant;
typedef void (*menuApi_print_t)(char *str, uint8_t isFocus) reentrant;
typedef void (*menuApi_clear_t)(void) reentrant;
#else
#include "stdint.h"
typedef void (*menuKeyTriggeredCbk_t)(uint8_t, void *);
// typedef (*menuApi_print_t)(char *str, uint8_t strLen, uint8_t isFocus);
typedef void (*menuApi_print_t)(char *str, uint8_t isFocus);
typedef void (*menuApi_clear_t)(void);
#endif

typedef struct __MENU_UNIT_STRUCT MenuUnit_t;
struct __MENU_UNIT_STRUCT
{
    char *caption;
    void *arg;
    menuKeyTriggeredCbk_t keyCbk;
};


#define MenuDisplayLineMax 0xff
#define MenuIsFocus 1
#define MenuNotFocus 0

typedef struct
{
    uint8_t maxDisplayLine;
    uint8_t currentFocusLine;
    uint8_t stackBufLen;
    uint8_t stackBufIdx;
    MenuUnit_t **stackBuf;
    // struct __menuChainNode *__node;
    menuApi_print_t print;
    menuApi_clear_t screenClear;
} menuHandle_t;

typedef struct
{
    uint8_t maxDisplayLine;
    uint16_t stackBufLen;
    uint8_t *stackBuf;
    menuApi_print_t print;
    menuApi_clear_t screenClear;
    MenuUnit_t *entry;
} menuCfg_t;

void menuInit(menuHandle_t *handle, menuCfg_t *cfg);

void menuRefresh(menuHandle_t *handle);
void menuGotoNewPage(menuHandle_t *handle, MenuUnit_t *m);
void menuGoBack(menuHandle_t *handle);

void menuUp(menuHandle_t *handle);
void menuDown(menuHandle_t *handle);
void menuKeyTriggeredHandle(menuHandle_t *handle, uint8_t keyId);

#define MenuEnd \
    {           \
        NULL, NULL, NULL}

#ifdef __cplusplus
_Extern_C_End
#endif

#endif /* ADC9D8F9_C29B_4623_8407_8DE33F28F7F6 */

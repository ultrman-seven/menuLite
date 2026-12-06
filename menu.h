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
typedef signed long int32_t;
typedef void (*menuKeyTriggeredCbk_t)(uint8_t, void *) reentrant;
// typedef (*menuApi_print_t)(char *str, uint8_t strLen, uint8_t isFocus) reentrant;
// typedef void (*menuApi_print_t)(char *str, uint8_t isFocus) reentrant;
typedef void (*menuCallback_t)(void *) reentrant;
typedef void (*menuApi_print_t)(const char *str, uint8_t isFocus, menuCallback_t cbk, void *arg) reentrant;
typedef void (*menuApi_clear_t)(menuCallback_t cbk, void *arg) reentrant;
#else
#include "stdint.h"
typedef void (*menuKeyTriggeredCbk_t)(uint8_t, void *);
// typedef (*menuApi_print_t)(char *str, uint8_t strLen, uint8_t isFocus);
// typedef void (*menuApi_print_t)(const char *str, uint8_t isFocus);
typedef void (*menuCallback_t)(void *);
typedef void (*menuApi_print_t)(const char *str, uint8_t isFocus, menuCallback_t cbk, void *arg);
typedef void (*menuApi_clear_t)(menuCallback_t cbk, void *arg);
#endif

// typedef struct __MENU_UNIT_STRUCT MenuUnit_t;
typedef struct __MENU_UNIT_STRUCT
{
    // const char *caption;
    char const *const caption;
    void *const arg;
    menuKeyTriggeredCbk_t const keyCbk;
}MenuUnit_t;

// #define MenuDisplayLineMax 0xff
#define MenuIsFocus 1
#define MenuNotFocus 0

enum
{
    MenuErrCode_Success = 0,
    MenuErrCode_Busy,
    MenuErrCode_StackFull,
    MenuErrCode_StackEmpty,
    MenuErrCode_ReachLineEdge,
    MenuErrCode_ParamIllegal,
    MenuErrCode_Count,
};

typedef uint8_t MenuErrCode_t;

typedef struct
{
    uint8_t maxDisplayLine;
    uint8_t currentFocusLine;
    uint8_t stackBufLen;
    uint8_t stackBufIdx;
    uint8_t lineCurrentIdx;

    // uint8_t fsm;
    // uint8_t isBusy;

    struct
    {
        uint8_t isBusy : 1;
        uint8_t fsm : 4;
    } flags;

    // MenuUnit_t **stackBuf;
    uint8_t *stackBuf;
    // struct __menuChainNode *__node;
    menuApi_print_t print;
    menuApi_clear_t screenClear;
} menuHandle_t;

typedef struct
{
    uint8_t maxDisplayLine; // 0xff max
    uint16_t stackBufLen;
    uint8_t *stackBuf;
    menuApi_print_t printAsync;
    menuApi_clear_t screenClearAsync;
    const MenuUnit_t *entry;
} menuCfg_t;

MenuErrCode_t menuInit(menuHandle_t *handle, menuCfg_t *cfg);
void menuLoop(menuHandle_t *handle);

uint8_t menuIsIdle(menuHandle_t *menuHandle_t);

MenuErrCode_t menuRefresh(menuHandle_t *handle);
MenuErrCode_t menuGotoNewPage(menuHandle_t *handle, const MenuUnit_t *m);
MenuErrCode_t menuGoBack(menuHandle_t *handle);

MenuErrCode_t menuUp(menuHandle_t *handle);
MenuErrCode_t menuDown(menuHandle_t *handle);

void menuKeyTriggeredHandle(menuHandle_t *handle, uint8_t keyId);

#define MenuBuildUnit(_caption, _arg, _cb) {(const char *)(_caption), (void *)(_arg), (menuKeyTriggeredCbk_t)(_cb)}

#define MenuEnd \
    {           \
        (const char *)(NULL), (void *)(NULL), (menuKeyTriggeredCbk_t)(NULL)}

#ifdef __cplusplus
_Extern_C_End
#endif

#endif /* ADC9D8F9_C29B_4623_8407_8DE33F28F7F6 */

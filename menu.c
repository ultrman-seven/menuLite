#include "menu.h"
#include "string.h"
#include "stdio.h"

typedef const MenuUnit_t *MenuUnitPtr_t;

/// @brief 压栈
/// @param handle
/// @param menuPtr
/// @return 0:成功 1:失败
inline static uint8_t __MenuPush(menuHandle_t *handle, MenuUnitPtr_t *menuPtr)
{
    if (handle->stackBufIdx < (handle->stackBufLen))
    {
        memcpy(handle->stackBuf + ((handle->stackBufIdx) * sizeof(MenuUnitPtr_t)), menuPtr, sizeof(MenuUnitPtr_t));
        // handle->stackBuf[handle->stackBufIdx] = *menuPtr;
        handle->stackBufIdx++;
        return 0;
    }
    return 1;
}

/// @brief 弹出
/// @param handle
/// @param menuBuf
/// @return 0:成功 1:失败
// inline static uint8_t __MenuPop(menuHandle_t *handle, MenuUnitPtr_t *menuBuf)
inline static uint8_t __MenuPop(menuHandle_t *handle)
{
    if (handle->stackBufIdx)
    {
        handle->stackBufIdx--;
        return 0;
    }
    return 1;
}

inline static uint8_t __MenuGetAndPop(menuHandle_t *handle, MenuUnitPtr_t *menuBuf)
{
    if (handle->stackBufIdx)
    {
        handle->stackBufIdx--;
        memcpy(menuBuf, handle->stackBuf + ((handle->stackBufIdx) * sizeof(MenuUnitPtr_t)), sizeof(MenuUnitPtr_t));
        // *menuBuf = handle->stackBuf[handle->stackBufIdx];
        return 0;
    }
    *menuBuf = NULL;
    return 1;
}

/// @brief 查看栈顶
/// @param handle
/// @param menuBuf
/// @return  0:成功 1:失败
inline static uint8_t __MenuTop(menuHandle_t *handle, MenuUnitPtr_t *menuBuf)
{
    if (handle->stackBufIdx)
    {
        memcpy(menuBuf, handle->stackBuf + ((handle->stackBufIdx - 1) * sizeof(MenuUnitPtr_t)), sizeof(MenuUnitPtr_t));
        // *menuBuf = handle->stackBuf[handle->stackBufIdx - 1];
        return 0;
    }
    *menuBuf = NULL;
    return 1;
}

enum
{
    MenuFsm_Printing_Normal = 0,
    MenuFsm_Printing_NeedTurnPage,
    // MenuFsm_,
    MenuFsm_Idle
};

#define MenuParamCheckNull(_p) \
    if (NULL == (_p))          \
    return MenuErrCode_ParamIllegal

MenuErrCode_t menuInit(menuHandle_t *handle, menuCfg_t *cfg)
{
    MenuParamCheckNull(handle);
    MenuParamCheckNull(cfg);
    // MenuParamCheckNull(cfg->entry);
    MenuParamCheckNull(cfg->stackBuf);
    MenuParamCheckNull(cfg->printAsync);
    MenuParamCheckNull(cfg->screenClearAsync);

    handle->maxDisplayLine = cfg->maxDisplayLine;
    handle->currentFocusLine = 0;
    handle->print = cfg->printAsync;
    handle->screenClear = cfg->screenClearAsync;
    // handle->stackBuf = (MenuUnit_t **)(cfg->stackBuf);
    handle->stackBuf = (uint8_t *)(cfg->stackBuf);
    handle->stackBufLen = cfg->stackBufLen / sizeof(MenuUnitPtr_t);
    handle->stackBufIdx = 0;
    handle->flags.fsm = MenuFsm_Idle;
    handle->flags.isBusy = 0;

    if (cfg->entry)
        return menuGotoNewPage(handle, cfg->entry);
    return MenuErrCode_Success;
}

static void _menuPrintCbk(void *arg) { ((menuHandle_t *)arg)->flags.isBusy = 0; }

#define MenuPrintFocus(_hd, _s)                                        \
    do                                                                 \
    {                                                                  \
        handle->flags.isBusy = 1;                                      \
        (_hd)->print((_s), MenuIsFocus, _menuPrintCbk, (void *)(_hd)); \
    } while (0)

#define MenuPrintNormal(_hd, _s)                                        \
    do                                                                  \
    {                                                                   \
        (_hd)->flags.isBusy = 1;                                        \
        (_hd)->print((_s), MenuNotFocus, _menuPrintCbk, (void *)(_hd)); \
    } while (0)

void menuLoop(menuHandle_t *handle)
{
    switch (handle->flags.fsm)
    {
    case MenuFsm_Printing_Normal:
        if (handle->flags.isBusy)
            break;
        if (handle->lineCurrentIdx == handle->maxDisplayLine)
        {
            handle->flags.fsm = MenuFsm_Idle;
            break;
        }
        {
            MenuUnitPtr_t m;
            if (__MenuTop(handle, &m))
            {
                handle->flags.fsm = MenuFsm_Idle;
                break;
            }
            if (m[handle->lineCurrentIdx].caption != NULL)
            {
                const char *s;
                s = m[handle->lineCurrentIdx].caption;
                if (handle->lineCurrentIdx == handle->currentFocusLine)
                    MenuPrintFocus(handle, s);
                else
                    MenuPrintNormal(handle, s);
                handle->lineCurrentIdx++;
            }
            else
            {
                handle->flags.fsm = MenuFsm_Idle;
            }
        }
        break;

    case MenuFsm_Printing_NeedTurnPage:
        if (handle->flags.isBusy)
            break;
        {
            MenuUnitPtr_t m;
            const char *s;
            if (__MenuTop(handle, &m))
            {
                handle->flags.fsm = MenuFsm_Idle;
                break;
            }
            if (handle->lineCurrentIdx < handle->currentFocusLine)
            {
                s = m[handle->lineCurrentIdx].caption;
                MenuPrintNormal(handle, s);
                handle->lineCurrentIdx++;
            }
            else if (handle->lineCurrentIdx == handle->currentFocusLine)
            {
                s = m[handle->lineCurrentIdx].caption;
                MenuPrintFocus(handle, s);
                handle->lineCurrentIdx++;
            }
            else
            {
                handle->flags.fsm = MenuFsm_Idle;
                break;
            }
        }
        break;

    default:
        break;
    }
}

MenuErrCode_t menuRefresh(menuHandle_t *handle)
{
    MenuUnitPtr_t m;
    if (handle->flags.fsm != MenuFsm_Idle)
        return MenuErrCode_Busy;
    if (__MenuTop(handle, &m))
        return MenuErrCode_StackEmpty;

    handle->flags.isBusy = 1;
    handle->screenClear(_menuPrintCbk, (void *)handle);
    if (handle->currentFocusLine < handle->maxDisplayLine)
    {
        handle->lineCurrentIdx = 0;
        handle->flags.fsm = MenuFsm_Printing_Normal;
    }
    else
    {
        handle->lineCurrentIdx = handle->currentFocusLine - handle->maxDisplayLine + 1;
        handle->flags.fsm = MenuFsm_Printing_NeedTurnPage;
    }
    return MenuErrCode_Success;
}

MenuErrCode_t menuGotoNewPage(menuHandle_t *handle, const MenuUnit_t *m)
{
    if (handle->flags.fsm != MenuFsm_Idle)
        return MenuErrCode_Busy;
    if (__MenuPush(handle, &m))
        return MenuErrCode_StackFull;
    handle->currentFocusLine = 0;
    return menuRefresh(handle);
}

MenuErrCode_t menuGoBack(menuHandle_t *handle)
{
    if (handle->flags.fsm != MenuFsm_Idle)
        return MenuErrCode_Busy;
    if (__MenuPop(handle))
        return MenuErrCode_StackEmpty;
    handle->currentFocusLine = 0;
    return menuRefresh(handle);
}

MenuErrCode_t menuUp(menuHandle_t *handle)
{
    if (handle->currentFocusLine)
    {
        uint8_t err;
        handle->currentFocusLine--;
        err = menuRefresh(handle);
        if (err)
            handle->currentFocusLine++;
        return err;
    }
    return MenuErrCode_ReachLineEdge;
}

MenuErrCode_t menuDown(menuHandle_t *handle)
{
    MenuUnitPtr_t m;
    if (__MenuTop(handle, &m))
        return MenuErrCode_StackEmpty;
    if (m[handle->currentFocusLine + 1].caption != NULL)
    {
        uint8_t err;
        handle->currentFocusLine++;
        err = menuRefresh(handle);
        if (err)
            handle->currentFocusLine--;
        return err;
    }
    return MenuErrCode_ReachLineEdge;
}

void menuKeyTriggeredHandle(menuHandle_t *handle, uint8_t keyId)
{
    MenuUnitPtr_t m;
    if (__MenuTop(handle, &m))
        return;

    if (m[handle->currentFocusLine].keyCbk != NULL)
        m[handle->currentFocusLine].keyCbk(keyId, m[handle->currentFocusLine].arg);
}

uint8_t menuIsIdle(menuHandle_t *handle) { return (MenuFsm_Idle == handle->flags.fsm); }

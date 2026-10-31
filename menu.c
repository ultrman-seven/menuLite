#include "menu.h"
#include "string.h"
#include "stdio.h"

typedef MenuUnit_t *MenuUnitPtr_t;

/// @brief 压栈
/// @param handle
/// @param menuPtr
/// @return 0:成功 1:失败
inline static uint8_t __MenuPush(menuHandle_t *handle, MenuUnitPtr_t *menuPtr)
{
    if (handle->stackBufIdx < (handle->stackBufLen))
    {
        // memcpy(handle->stackBuf + ((handle->stackBufIdx)), menuPtr, sizeof(MenuUnitPtr_t));
        handle->stackBuf[handle->stackBufIdx] = *menuPtr;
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
        // memcpy(menuBuf, handle->stackBuf + ((handle->stackBufIdx)), sizeof(MenuUnitPtr_t));
        handle->stackBufIdx--;
        *menuBuf = handle->stackBuf[handle->stackBufIdx];
        return 0;
    }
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
        // memcpy(menuBuf, handle->stackBuf + ((handle->stackBufIdx)), sizeof(MenuUnitPtr_t));
        *menuBuf = handle->stackBuf[handle->stackBufIdx - 1];
        return 0;
    }
    return 1;
}

void menuInit(menuHandle_t *handle, menuCfg_t *cfg)
{
    handle->maxDisplayLine = cfg->maxDisplayLine;
    handle->currentFocusLine = 0;
    handle->print = cfg->print;
    handle->screenClear = cfg->screenClear;
    handle->stackBuf = (MenuUnit_t **)(cfg->stackBuf);
    handle->stackBufLen = cfg->stackBufLen / sizeof(MenuUnitPtr_t);
    handle->stackBufIdx = 0;

    menuGotoNewPage(handle, cfg->entry);
}

void menuRefresh(menuHandle_t *handle)
{
    MenuUnitPtr_t m;
    unsigned short lineCnt = 0;
    char *s;
    if (__MenuTop(handle, &m))
        return;
    handle->screenClear();

    if (handle->currentFocusLine < handle->maxDisplayLine)
    {
        while (m->caption != NULL)
        {
            s = m->caption;
            if (lineCnt == handle->currentFocusLine)
                handle->print(s, MenuIsFocus);
            else
                handle->print(s, MenuNotFocus);
            lineCnt++;
            m++;
            if (lineCnt == handle->maxDisplayLine)
                break;
        }
    }
    else
    {
        lineCnt = handle->currentFocusLine - handle->maxDisplayLine + 1;
        while (lineCnt < handle->currentFocusLine)
        {
            s = m[lineCnt].caption;
            handle->print(s, MenuNotFocus);
            lineCnt++;
        }
        s = m[lineCnt].caption;
        handle->print(s, MenuIsFocus);
    }
}

void menuGotoNewPage(menuHandle_t *handle, MenuUnit_t *m)
{
    __MenuPush(handle, &m);
    handle->currentFocusLine = 0;
    menuRefresh(handle);
}

void menuGoBack(menuHandle_t *handle)
{
    __MenuPop(handle);
    handle->currentFocusLine = 0;
    menuRefresh(handle);
}

void menuUp(menuHandle_t *handle)
{
    if (handle->currentFocusLine)
    {
        handle->currentFocusLine--;
        menuRefresh(handle);
    }
}

void menuDown(menuHandle_t *handle)
{
    MenuUnitPtr_t m;
    if (__MenuTop(handle, &m))
        return;
    if (m[handle->currentFocusLine + 1].caption != NULL)
    {
        handle->currentFocusLine++;
        menuRefresh(handle);
    }
}

void menuKeyTriggeredHandle(menuHandle_t *handle, uint8_t keyId)
{
    MenuUnitPtr_t m;
    if (__MenuTop(handle, &m))
        return;

    if (m[handle->currentFocusLine].keyCbk != NULL)
        m[handle->currentFocusLine].keyCbk(keyId, m[handle->currentFocusLine].arg);
}

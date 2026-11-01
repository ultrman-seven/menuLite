#include "stdlib.h"
#include "menu.h"
#include "stdio.h"
#include "conio.h"

#define AppKeyId_Left 0
#define AppKeyId_Right 1
#define AppKeyId_Enter 2
#define AppKeyId_Space 3

menuHandle_t menu;
#define AppBufLen 128
uint8_t appBuf[AppBufLen];

const char *keyName[] = {
    "left", "right", "enter", "space"};

#define DbgInitVal_A 100
#define DbgInitVal_B 200

#define _DbgConstVal2Str(_val) #_val
#define DbgConstVal2Str(_val) _DbgConstVal2Str(_val)

typedef struct
{
    char cap[8];
    int val;
} intVal_t;
intVal_t intValA = {DbgConstVal2Str(DbgInitVal_A), DbgInitVal_A};
intVal_t intValB = {DbgConstVal2Str(DbgInitVal_B), DbgInitVal_B};

void pcKeyCbk(uint8_t id, void *arg)
{
    (void)arg;
    if (id >= 4)
        return;
    system("cls");
    printf("you pressed the %s key!\n", keyName[id]);
    printf("up or down to back to the menu");
}

void pcGo2Next(uint8_t id, void *arg)
{
    (void)id;
    menuGotoNewPage(&menu, (MenuUnit_t *)arg);
}

void pcGoBack(uint8_t id, void *arg)
{
    (void)id;
    (void)arg;
    menuGoBack(&menu);
}

void pcValModifyInt(uint8_t id, void *arg)
{
    if (AppKeyId_Left == id)
        ((intVal_t *)arg)->val--;
    else if (AppKeyId_Right == id)
        ((intVal_t *)arg)->val++;
    sprintf(((intVal_t *)arg)->cap, "%d", ((intVal_t *)arg)->val);
    menuRefresh(&menu);
}

MenuUnit_t fooMenu[] = {
    {.caption = "foo menu name 1", .keyCbk = NULL, .arg = NULL},
    {.caption = "foo menu name 2", .keyCbk = NULL, .arg = NULL},
    {.caption = "foo menu name 3", .keyCbk = NULL, .arg = NULL},
    {.caption = "foo menu name 4", .keyCbk = NULL, .arg = NULL},
    {.caption = "foo menu name 5", .keyCbk = NULL, .arg = NULL},
    {.caption = "enter yourself", .keyCbk = pcGo2Next, .arg = fooMenu},
    {.caption = "go back", .keyCbk = pcGoBack, .arg = NULL},
    MenuEnd};

MenuUnit_t mainMenu[] = {
    {.caption = "aaa", .keyCbk = pcKeyCbk},
    {.caption = "just a new menu", .keyCbk = pcGo2Next, .arg = fooMenu},
    {.caption = "ccc", .keyCbk = NULL},
    {.caption = intValA.cap, .keyCbk = pcValModifyInt, .arg = &intValA},
    {.caption = intValB.cap, .keyCbk = pcValModifyInt, .arg = &intValB},
    MenuEnd};

void pcPrintCaption(const char *s, uint8_t isFocus, menuCallback_t cbk, void *arg)
{
    if (isFocus)
        printf(">>%s\n", s);
    else
        printf("  %s\n", s);
    cbk(arg);
}
void pcClear(menuCallback_t cbk, void *arg)
{
    system("cls");
    cbk(arg);
}

int main(int argc, char const *argv[])
{
    {
        menuCfg_t cfg;
        cfg.printAsync = pcPrintCaption;
        cfg.screenClearAsync = pcClear;
        cfg.entry = mainMenu;
        cfg.maxDisplayLine = 4;
        cfg.stackBuf = appBuf;
        cfg.stackBufLen = AppBufLen;
        // printf("init start\r\n");
        menuInit(&menu, &cfg);
        // printf("init ok\r\n");
    }

    int ch;
    int cntUp = 0;
    int cntDown = 0;

    while (1)
    {
        menuLoop(&menu);
        if (cntUp)
            if (menuIsIdle(&menu))
            {
                --cntUp;
                menuUp(&menu);
            }
        if (cntDown)
            if (menuIsIdle(&menu))
            {
                --cntDown;
                menuDown(&menu);
            }

        if (_kbhit())
            ch = _getch();
        else
            continue;

        if (0x1B == ch) /* Press ESC to quit... */
            return 0;

        if (ch == ' ') // space
        {
            menuKeyTriggeredHandle(&menu, AppKeyId_Space);
            continue;
        }
        if (ch == 13) // enter
        {
            menuKeyTriggeredHandle(&menu, AppKeyId_Enter);
            continue;
        }
        ch = _getch();
        switch (ch)
        {
        case 72: // arrow Up
            if (menuUp(&menu))
                ++cntUp;
            break;
        case 80: // arrow Down
            if (menuDown(&menu))
                ++cntDown;
            break;
        case 75: // arrow Left
            menuKeyTriggeredHandle(&menu, AppKeyId_Left);
            break;
        case 77: // arrow Right
            menuKeyTriggeredHandle(&menu, AppKeyId_Right);
            break;
        default:
            break;
        }
    }

    return 0;
}

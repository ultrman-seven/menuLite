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

typedef struct
{
    char cap[8];
    int val;
} intVal_t;
intVal_t intValA = {{0}, 100};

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

// int a = 100;

MenuUnit_t mainMenu[] = {
    {.caption = "aaa", .keyCbk = pcKeyCbk},
    {.caption = "just a new menu", .keyCbk = pcGo2Next, .arg = fooMenu},
    {.caption = "ccc", .keyCbk = NULL},
    {.caption = intValA.cap, .keyCbk = pcValModifyInt, .arg = &intValA},
    MenuEnd};

void pcPrintCaption(char *s, uint8_t isFocus)
{
    if (isFocus)
        printf(">>%s\n", s);
    else
        printf("  %s\n", s);
}
void pcClear(void)
{
    system("cls");
}

int main(int argc, char const *argv[])
{
    {
        menuCfg_t cfg;
        cfg.print = pcPrintCaption;
        cfg.screenClear = pcClear;
        cfg.entry = mainMenu;
        cfg.maxDisplayLine = 4;
        cfg.stackBuf = appBuf;
        cfg.stackBufLen = AppBufLen;
        // printf("init start\r\n");
        menuInit(&menu, &cfg);
        // printf("init ok\r\n");
    }

    int ch;
    while ((ch = _getch()) != 0x1B) /* Press ESC to quit... */
    {
        if (ch == 13) // enter
        {
            menuKeyTriggeredHandle(&menu, AppKeyId_Enter);
            continue;
        }
        ch = _getch();
        switch (ch)
        {
        case 72: // arrow Up
            menuUp(&menu);
            break;
        case 80: // arrow Down
            menuDown(&menu);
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

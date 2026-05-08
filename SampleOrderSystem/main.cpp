#include <windows.h>
#include "Controller/MainController.h"

int main() {
    // UTF-8 콘솔 설정 (한글 출력)
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    MainController app;
    app.run();
    return 0;
}

// EjemploWinAPI.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

#include <iostream>
#include <windows.h>

//Firma de función de windows
//HWND : Handle a una ventana (identificador)
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

#define ID_BOTON_1 1000
#define ID_BOTON_RESULTADO 1001


int main()
{
    std::cout << "Presiona cualquier tecla para crear una ventana\n";
    //std::cin.get();

    //Aqui empieza el mundo winAPI
    //Nombre de la ventana
    const WCHAR CLASS_NAME[] = L"MiVentanaClase";

    //estructura que define las características de la ventana
    WNDCLASS wc = { 0 }; //Settear todos los campos en 0
    //Asignar la función de callback que respondera a los mensajes de la ventana
    wc.lpfnWndProc = WindowProc;
    //Obtener el handle del programa
    wc.hInstance = GetModuleHandle(NULL);
    //NOMBRE DE LA CLASE DE VENTANA
    wc.lpszClassName = CLASS_NAME;
    //Cursor de ventana 
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    //Color de fondo
    wc.hbrBackground = CreateSolidBrush(RGB(160, 255, 180));
    //Icono
    //Regitrar la clase de ventana
    RegisterClass(&wc);

    //Crear la ventana
    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        L"Hola Mundo",
        WS_OVERLAPPEDWINDOW,

        CW_USEDEFAULT, CW_DEFAULT,

        //Size

        800,600,
        NULL,
        NULL,
        wc.hInstance,
        NULL
        );
    if (hwnd == NULL)
    {
        std::cout << "Fallo al crear ventana\n";
        return 0;
    }
    else
    {
        std::cout << "Ventana creada con exito\n";
    }

    HWND labelInstruccion = CreateWindowEx(
    0,
        L"STATIC",
        L"Presiona el boton para ver que pasa",
        WS_CHILD | WS_VISIBLE,
        50,50,300,50,
        hwnd,
        NULL,
        wc.hInstance,
        NULL
    );
    HWND boton = CreateWindowEx(
        0,
        L"BUTTON",
        L"TOUCHME",
        WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON,
        50,100,150,50,
        hwnd,
        (HMENU)ID_BOTON_1,
        wc.hInstance,
        NULL
    );
    HWND botonRes = CreateWindowEx(
        0,
        L"BUTTON",
        L"TOUCHME",
        WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON,
        50, 100, 150, 50,
        hwnd,
        (HMENU)ID_BOTON_RESULTADO,
        wc.hInstance,
        NULL
    );

    ShowWindow(hwnd, SW_SHOW);

    UpdateWindow(hwnd);

    MSG msg = { 0 };
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
        //Responder al click del botón
        case
        WM_COMMAND:
            if (LOWORD(wParam) == ID_BOTON_1 && HIWORD(wParam) == BN_CLICKED)
            {
                std::cout << "Boton presionado\n" << std::endl;
            }
                return 0;
    case  WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
}
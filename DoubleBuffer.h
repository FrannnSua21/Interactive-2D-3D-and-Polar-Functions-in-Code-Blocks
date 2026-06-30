#ifndef DOUBLEBUFFER_H_INCLUDED
#define DOUBLEBUFFER_H_INCLUDED

class DoubleBuffer
{
private:
    HDC     hdcMemoria;
    HBITMAP bitmapMemoria;
    HBITMAP bitmapNuevo;
    int     ancho;
    int     alto;

public:
    DoubleBuffer() : hdcMemoria(NULL), bitmapMemoria(NULL), bitmapNuevo(NULL), ancho(0), alto(0) {}

    HDC Iniciar(HDC hdc, HWND hwnd)
    {
        RECT rect;
        GetClientRect(hwnd, &rect);
        ancho = rect.right;
        alto  = rect.bottom;

        hdcMemoria    = CreateCompatibleDC(hdc);
        bitmapNuevo   = CreateCompatibleBitmap(hdc, ancho, alto);
        bitmapMemoria = (HBITMAP)SelectObject(hdcMemoria, bitmapNuevo);

         HBRUSH hBrush = CreateSolidBrush(GetSysColor(COLOR_BTNFACE));
        // HBRUSH hBrush = CreateSolidBrush(RGB(0, 0, 0));
        RECT r = {0, 0, ancho, alto};
        FillRect(hdcMemoria, &r, hBrush);
        DeleteObject(hBrush);
        return hdcMemoria;
    }

    void Dibujar(HDC hdc)
    {
        BitBlt(hdc, 0, 0, ancho, alto, hdcMemoria, 0, 0, SRCCOPY);
    }

    void Eliminar()
    {
        SelectObject(hdcMemoria, bitmapMemoria);
        DeleteObject(bitmapNuevo);
        DeleteDC(hdcMemoria);
    }

    ~DoubleBuffer() {}
};

#endif // DOUBLEBUFFER_H_INCLUDED

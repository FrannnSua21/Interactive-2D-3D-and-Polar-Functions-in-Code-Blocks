#ifndef GRAFICO_H_INCLUDED
#define GRAFICO_H_INCLUDED

#include "Modo.h"

class Grafico
{
protected:
    HDC hdc;
    RECT rect;
    HWND hwnd;

    float xc, yc, xa, ya;
    float mmmFuncion2D, mmmPolar2D;
    float mmmFuncion3D, mmmPolar3D;
    float Rx;

    Modo modo = FUNC;

public:
    Grafico() : xc(0.0f), yc(0.0f), xa(0.0f), ya(0.0f), mmmFuncion2D(0.0f), mmmPolar2D(0.0f),
                mmmFuncion3D(0.0f), mmmPolar3D(0.0f), Rx(10.0f), hdc(nullptr)
    {
        rect = {0, 0, 0, 0};
    }

    void setModo(Modo m)
    {
        this->modo = m;
    }
    void setHDC(HDC hdc)
    {
        this->hdc = hdc;
    }

    void IngresarRango(float Rx)
    {
        this->Rx = Rx;
    }

    void setTamanio(float xa)
    {
        this->xa = xa;
    }

    void setCentro(float xc, float yc)
    {
        this->xc = xc;
        this->yc = yc;
    }

    RECT retRECT()
    {

        return {xc - xa, yc - xa, xc + xa, yc + xa};
    }

    void setRECT(RECT &rect)
    {
        this->rect = rect;
    }

    void modificarRango(float Rx)
    {
        this->Rx += Rx;
    }

    float getR()
    {
        return Rx;
    }

    virtual void GraficarEjes() = 0;
    virtual void Animar() = 0;
    virtual void Graficar() = 0;
    virtual Modo retModo() = 0;
};

#endif

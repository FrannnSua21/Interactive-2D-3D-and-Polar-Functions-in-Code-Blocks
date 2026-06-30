#ifndef GRAFICO2D_H_INCLUDED
#define GRAFICO2D_H_INCLUDED

#include "Grafico.h"
#include "resource.h"

class Grafico2D : public Grafico
{
private:
    float A, B, C, D;
    int opFun, opPolar;

    float calcularFuncionnn(float x)
    {
    }

    float calcularPolarrr(float ang)
    {
    }

    void GraficarPunto(float x, float y, COLORREF color = RGB(255, 0, 0))
    {
        SetPixel(hdc, x, y, color);
    }

    void Escalar(float x, float y, float &px, float &py)
    {
        float escala = xa;
        float posx = x * escala / Rx;
        float posy = y * escala / Rx;

        px = xc + posx;
        py = yc - posy;
    }

    void GraficarEjes() override
    {
        MoveToEx(hdc, xc - xa, yc, nullptr);
        LineTo(hdc, xc + xa, yc);

        MoveToEx(hdc, xc, yc - xa, nullptr);
        LineTo(hdc, xc, yc + xa);
    }

    void GraficarMarcas()
    {
        SetBkMode(hdc, TRANSPARENT);

        int tam = 5;
        char texto[10];

        for (float i = -Rx; i <= Rx; i += 1.0f)
        {
            if (i == 0)
                continue;

            float px, py;
            Escalar(i, 0, px, py);

            MoveToEx(hdc, px, yc - tam, nullptr);
            LineTo(hdc, px, yc + tam);

            sprintf(texto, "%g", i);
            TextOut(hdc, px - 5, yc + tam + 2, texto, strlen(texto));
        }

        for (float i = -Rx; i <= Rx; i += 1.0f)
        {
            if (i == 0)
                continue;

            float px, py;
            Escalar(0, i, px, py);

            MoveToEx(hdc, xc - tam, py, nullptr);
            LineTo(hdc, xc + tam, py);

            sprintf(texto, "%g", i);
            TextOut(hdc, xc + tam + 2, py - 7, texto, strlen(texto));
        }

        SetBkMode(hdc, OPAQUE);
    }

    void graficarPolar2D()
    {
        float x, y, var = 0.001f;
        float r, ang;
        float px, py;
        bool primerPunto = true;

        for (ang = 0; ang <= 8 * PI; ang += var)
        {
            r = CalcularPolar(ang);

            x = r * cos(ang);
            y = r * sin(ang);

            Escalar(x, y, px, py);

            if (x < -Rx || x > Rx || y < -Rx || y > Rx)
            {
                primerPunto = true;
                continue;
            }

            if (primerPunto)
            {
                MoveToEx(hdc, (int)px, (int)py, nullptr);
                primerPunto = false;
            }
            else
                LineTo(hdc, (int)px, (int)py);
        }
    }

    void graficarFunciones2D()
    {
        float x, y, var = 0.001f;
        float xini = -Rx, xfin = Rx;
        float px, py;
        bool primerPunto = true;

        for (x = xini; x < xfin; x += var)
        {
            y = CalcularFuncion(x);

            Escalar(x, y, px, py);

            if (y < -Rx || y > Rx)
            {
                primerPunto = true;
                continue;
            }

            SetPixel(hdc, px, py, RGB(255, 0, 0));
        }
    }

    float CalcularFuncion(float x)
    {
        switch (opFun)
        {
        case 1:
            return A * sin(B * x + C - mmmFuncion2D) + D;
        case 2:
            return A * cos(B * x + C - mmmFuncion2D) + D;
        case 3:
            return A * tan(B * x + C - mmmFuncion2D) + D;
        case 4:
            return A * sin(B * x - mmmFuncion2D) * cos(2.0f * B * x + C) + D;
        case 5:
            return A * sin(B * x - mmmFuncion2D) * exp(-0.1f * x * x) + D;
        case 6:
            return A * sin(B * x - mmmFuncion2D) * sin(B * 0.25f * x + C) + D;
        case 7:
            return A * sin(B * x + C * sin(B * x) - mmmFuncion2D) + D;
        case 8:
        {
            float t = B * x - mmmFuncion2D + 0.0001f;
            return A * sin(PI * t) / (PI * t) + D;
        }
        case 9:
            return A * sin(B * x - mmmFuncion2D) * cos(B * x * 0.5f + C) + A * 0.5f * cos(2.0f * B * x - mmmFuncion2D) + D;
        case 10:
            return A * (sin(B * x - mmmFuncion2D) + sin(3.0f * B * x - mmmFuncion2D) / 3.0f + sin(5.0f * B * x - mmmFuncion2D) / 5.0f + sin(7.0f * B * x - mmmFuncion2D) / 7.0f + sin(9.0f * B * x - mmmFuncion2D) / 9.0f + sin(11.0f * B * x - mmmFuncion2D) / 11.0f + sin(13.0f * B * x - mmmFuncion2D) / 13.0f + sin(15.0f * B * x - mmmFuncion2D) / 15.0f) + D;
        case 11:
            return A * sin(3.0f * B * x + C * cos(2.0f * x) - mmmFuncion2D) + D;
        case 12:
            return A * (exp(cos(B * x - mmmFuncion2D)) - 2.0f * cos(4.0f * (B * x - mmmFuncion2D)) - pow(sin((B * x - mmmFuncion2D) / 12.0f), 5.0f)) * 0.3f + D;
        case 13:

            return A * (exp(-pow(B * x - mmmFuncion2D - 2.0f, 2.0f)) - exp(-pow(B * x + mmmFuncion2D - 2.0f, 2.0f))) + D;

        case 14:

        {
            float t = B * x - mmmFuncion2D;
            return A * (1.0f / (1.0f + exp(-4.0f * t))) * sin(3.0f * t) + D;
        }

        case 15:

            return A * (sin(B * x - mmmFuncion2D) + sin(B * x * 1.5f - mmmFuncion2D * 1.5f) * 0.6f + sin(B * x * 2.5f - mmmFuncion2D * 2.5f) * 0.3f) + D;

        case 16:

        {
            float fase = B * x * (1.0f + 0.08f * x) - mmmFuncion2D;
            return A * sin(fase) * exp(-0.02f * x * x) + D;
        }

        case 17:

            return A * sin(B * x - mmmFuncion2D) * (1.0f + 0.6f * sin(0.3f * B * x - mmmFuncion2D * 0.2f)) + D;

        case 18:

            return A * (sin(B * x - mmmFuncion2D) - sin(3.0f * B * x - mmmFuncion2D) / 9.0f + sin(5.0f * B * x - mmmFuncion2D) / 25.0f - sin(7.0f * B * x - mmmFuncion2D) / 49.0f + sin(9.0f * B * x - mmmFuncion2D) / 81.0f) + D;

        case 19:

            return A * cosh(B * x * 0.5f) * cos(mmmFuncion2D * 0.5f) + D;

        case 20:

            return A * sin(B * x * x * 0.3f - mmmFuncion2D) + D;

        case 21:

        {
            float t = B * x - mmmFuncion2D * 1.5f;
            float sech = 1.0f / cosh(t * 0.7f);
            return A * sech * sech * 2.0f + D;
        }

        case 22:

            return A * (1.0f + C * sin(0.2f * B * x - mmmFuncion2D * 0.3f)) * sin(B * x - mmmFuncion2D) + D;

        case 23:

        {
            float t = x * 0.4f - mmmFuncion2D;
            return A * (1.0f - cos(B * t)) * 0.5f + D;
        }

        case 24:

            return A * (sin(B * x - mmmFuncion2D) - sin(2.0f * B * x - mmmFuncion2D) * 0.50f + sin(3.0f * B * x - mmmFuncion2D) * 0.33f - sin(4.0f * B * x - mmmFuncion2D) * 0.25f + sin(5.0f * B * x - mmmFuncion2D) * 0.20f - sin(6.0f * B * x - mmmFuncion2D) * 0.17f + sin(7.0f * B * x - mmmFuncion2D) * 0.14f - sin(8.0f * B * x - mmmFuncion2D) * 0.12f) + D;

        case 25:

            return A * sin(B * x + C) * cos(mmmFuncion2D) + D;

        case 26:

            return A * (sin(B * x - mmmFuncion2D) + 0.3f * pow(sin(B * x - mmmFuncion2D), 3.0f) + 0.15f * cos(2.0f * B * x + C - mmmFuncion2D)) + D;

        case 27:

        {
            float t = B * x - mmmFuncion2D;
            return A * (exp(-t * t * 0.5f) * sin(4.0f * t) + 0.5f * exp(-(t - 3.0f) * (t - 3.0f) * 0.5f) * sin(4.0f * (t - 3.0f)) + 0.25f * exp(-(t - 6.0f) * (t - 6.0f) * 0.5f) * sin(4.0f * (t - 6.0f))) + D;
        }

        case 28:

        {
            float t = B * x - mmmFuncion2D;
            return A * exp(-t * t * 0.3f) * (1.0f + sin(3.0f * t)) * 0.5f + D;
        }

        case 29:

            return A * (sin(B * x - mmmFuncion2D) + sin((B + 0.15f * C) * x - mmmFuncion2D)) * 0.5f + D;

        case 30:

        {
            float env = exp(-0.03f * pow(B * x - mmmFuncion2D - 3.0f, 2.0f));
            float osc = sin(3.0f * B * x - mmmFuncion2D * 2.0f);
            float barr = (fabs(B * x) < 1.5f) ? 0.25f : 1.0f;
            return A * env * osc * barr + D;
        }

        default:
            return A * sin(B * x + C - mmmFuncion2D) + D;
        }
    }

    float CalcularPolar(float ang)
    {
        switch (opPolar)
        {
        case 1:
            return 3 * cos(2 * ang);
        case 2:
            return 3 * sin(3 * ang);
        case 3:
            return 2 * cos(4 * ang);
        case 4:
            return 2 * sin(5 * ang);
        case 5:
            return 3.0f * (1.0f + cos(ang));
        case 6:
            return A * (1.0f + 2.0f * cos(ang));
        case 7:
        {
            float val = A * A * cos(2.0f * ang);
            return (val >= 0.0f) ? sqrt(val) : 0.0f;
        }
        case 8:
        {
            float val = 4.0f * cos(2.0f * ang) + 1.0f * sin(2.0f * ang);
            return (val >= 0.0f) ? A * sqrt(val) : 0.0f;
        }
        case 9:
            return A * cos((5.0f / 7.0f) * ang);
        case 10:
            return A * (exp(sin(ang)) - 2.0f * cos(4.0f * ang) + pow(sin((2.0f * ang - PI) / 24.0f), 5.0f));
        case 11:

            return A * ang * 0.15f + 0.1f;

        case 12:

            return A * exp(0.12f * ang);

        case 13:

            return A * fabs(cos(3.5f * ang));

        case 14:

            return A * sin(2.0f * ang) * cos(2.0f * ang);

        case 15:

            return A * (1.0f + cos(ang) + 0.4f * cos(2.0f * ang));

        case 16:

        {
            float k = 3.0f;
            return A * (1.0f + 0.4f * cos(k * ang));
        }

        case 17:

        {
            float c = A;
            float val = c * (1.0f + sin(ang)) / (1.0f + cos(ang) * cos(ang) + 0.01f);
            return fabs(val) < 6.0f ? val : 0.0f;
        }

        case 18:

            return A * cos(2.0f * ang) * (1.0f + 0.3f * sin(4.0f * ang));

        case 19:

            return A * (1.0f + 0.5f * cos(6.0f * ang) + 0.3f * cos(12.0f * ang) + 0.15f * cos(18.0f * ang) + 0.08f * cos(24.0f * ang) + 0.04f * cos(30.0f * ang));

        case 20:

        {
            float c = ang + 0.001f;
            float val = 3.0f * A * sin(c) * cos(c) / (pow(sin(c), 3.0f) + pow(cos(c), 3.0f) + 0.001f);
            return fabs(val) < 6.0f ? val : 0.0f;
        }

        case 21:

            return A * fabs(cos(6.0f * ang)) * (1.0f + 0.4f * sin(3.0f * ang));

        case 22:

        {
            float R = 1.0f, r = 0.4f * A, d = 0.7f * A;
            return sqrt(pow((R - r) * cos(ang) + d * cos((R - r) / r * ang), 2.0f) + pow((R - r) * sin(ang) - d * sin((R - r) / r * ang), 2.0f));
        }

        case 23:

        {
            float a = 1.5f * A, k = 1.0f * A;
            float val = a / (cos(ang) + 0.001f) + k;
            return fabs(val) < 8.0f ? val : 0.0f;
        }

        case 24:

        {
            float val = A * 4.0f * sin(ang) * sin(ang) * cos(ang);
            return val >= 0.0f ? val : 0.0f;
        }

        case 25:

        {
            float val = 2.0f * A * sin(ang) * tan(ang);
            return fabs(val) < 6.0f ? val : 0.0f;
        }

        case 26:

        {
            float val = A * sqrt(fabs(ang) * 0.5f);
            return val;
        }

        case 27:

            return A * (0.5f + cos(ang));

        case 28:

            return A * fabs(cos((7.0f / 5.0f) * ang));

        case 29:

            return A * (1.0f + 0.6f * sin(8.0f * ang) + 0.3f * sin(16.0f * ang));

        case 30:

            return A * (0.3f * ang + 1.0f) * (1.0f + 0.35f * cos(3.0f * ang));
        default:
            return 1.0f * (1.0f + cos(ang));
        }
    }

public:
    static const char *nombresFun2D[];
    static const char *nombresPolar2D[];
    static const int totalFun2D;
    static const int totalPol2D;

    Grafico2D() : opFun(1), opPolar(1), A(1.0f), B(1.0f), C(0.0f), D(0.0f) {}

    void Graficar()
    {
        GraficarEjes();

        if (modo == FUNC)
            graficarFunciones2D();
        if (modo == POLAR)
            graficarPolar2D();
    }

    void IngresarParametrosDeFuncion(float A = 1.0f, float B = 1.0f, float C = 0.0f, float D = 0.0f)
    {
        this->A = A;
        this->B = B;
        this->C = C;
        this->D = D;
    }

    void setA(float val)
    {
        A = val;
    }
    void setB(float val)
    {
        B = val;
    }
    void setC(float val)
    {
        C = val;
    }
    void setD(float val)
    {
        D = val;
    }

    float getA() const
    {
        return A;
    }
    float getB() const
    {
        return B;
    }
    float getC() const
    {
        return C;
    }
    float getD() const
    {
        return D;
    }

    void modificarA(float delta)
    {
        A += delta;
    }
    void modificarB(float delta)
    {
        B += delta;
    }
    void modificarC(float delta)
    {
        C += delta;
    }
    void modificarD(float delta)
    {
        D += delta;
    }

    void Animar() override
    {
        if (modo == FUNC)
            mmmFuncion2D += 0.05f;
        if (modo == POLAR)
            mmmPolar2D += 0.05f;
    }

    void setOpFun(int op)
    {
        opFun = op;
    }
    void setOpPolar(int op)
    {
        opPolar = op;
    }

    Modo retModo()
    {
        return modo;
    }

    static const char *retFunc2D(int i)
    {
        return nombresFun2D[i];
    }

    static const char *retPolar2D(int i)
    {
        return nombresPolar2D[i];
    }

    static int retTotalFunc2D()
    {
        return totalFun2D;
    }

    static int retTotalPolar2D()
    {
        return totalPol2D;
    }

    ~Grafico2D() {}
};

inline const char *Grafico2D::nombresFun2D[] =
    {
        "1. Seno", "2. Coseno", "3. Tangente",
        "4. Latido", "5. Campana", "6. Marea",
        "7. Vibrato", "8. Sinc", "9. Interferencia",
        "10. Onda Cuadrada", "11. Lissajous", "12. Mariposa",
        "13. Pulso Doble", "14. Onda de Choque", "15. Acorde",
        "16. Doppler", "17. Respiracion", "18. Triangular",
        "19. Catenaria", "20. Fresnel", "21. Soliton",
        "22. Modulacion AM", "23. Cicloide", "24. Dientes de Sierra",
        "25. Onda Estacionaria", "26. Caos de Duffing", "27. Eco",
        "28. Espiculo Solar", "29. Intermodulacion", "30. Tunel Cuantico"};

inline const char *Grafico2D::nombresPolar2D[] =
    {
        "1. Rosa 4 Petalos", "2. Rosa 3 Petalos", "3. Rosa 8 Petalos",
        "4. Rosa 10 Petalos", "5. Cardioide", "6. Caracol Pascal",
        "7. Lemniscata", "8. Curva Diablo", "9. Rosa Mandalica",
        "10. Mariposa Polar", "11. Espiral Arquimedes", "12. Espiral Logaritmica",
        "13. Estrella 7 Puntas", "14. Dudeny", "15. Cicloide Polar",
        "16. Epicicloide", "17. Strophoid", "18. Trebol Cuadrifolio",
        "19. Mandala", "20. Hoja de Descartes", "21. Petal Storm",
        "22. Hipotrocoide", "23. Concoide Nicomedes", "24. Bifolium",
        "25. Cissoid Diocles", "26. Espiral de Fermat", "27. Limazon",
        "28. Rosa 7/5", "29. Aracnido", "30. Galaxia Polar"};

inline const int Grafico2D::totalFun2D = sizeof(nombresFun2D) / sizeof(nombresFun2D[0]);
inline const int Grafico2D::totalPol2D = sizeof(nombresPolar2D) / sizeof(nombresPolar2D[0]);

#endif

#ifndef GRAFICO3D_H_INCLUDED
#define GRAFICO3D_H_INCLUDED

#include "Grafico.h"
#include "resource.h"

#include <algorithm>

class Puntos
{
public:
    float x, y, z;
};

class Grafico3D : public Grafico
{
private:
    float radianes_x, radianes_y, radianes_z;
    int opFun, opPolar;

    bool Rotar_AutomaticoFunc;
    bool Rotar_AutomaticoPol;

    bool configurandoFuncion;
    bool configurandoPolar;

    float velocidad_rotacion_automatica;

    float fun3d_var;
    float fun3d_divisor;

    float pol3d_varTheta;
    float pol3d_varPhi;
    float pol3d_multTheta;
    float pol3d_multPhi;
    float pol3d_varPhi2;
    float pol3d_multTheta2;

    float calcularFuncion(float x, float z)
    {
        float r = sqrt(x * x + z * z);
        switch (opFun)
        {
        case 1:
            return sin(r - mmmFuncion3D) / (r + 0.1f);
        case 2:
            return sin(x + mmmFuncion3D) * cos(z + mmmFuncion3D);
        case 3:
            return cos(r - mmmFuncion3D);
        case 4:
            return (x * x - z * z) / 10.0f * cos(mmmFuncion3D);
        case 5:
            return sin(x * 0.5f + mmmFuncion3D) * 1.5f + sin(z * 0.5f + mmmFuncion3D) * 1.5f;
        case 6:

        {
            float r2 = sqrt((x - 1.5f) * (x - 1.5f) + z * z) + 0.0001f;
            return sin(r - mmmFuncion3D) / (r + 0.1f) + sin(r2 - mmmFuncion3D) / (r2 + 0.1f);
        }
        case 7:

            return exp(-0.3f * r * r) * 3.0f * cos(mmmFuncion3D * 0.5f) - exp(-1.5f * r * r) * 1.5f;
        case 8:

            return sin(x * 0.8f + z * 0.6f - mmmFuncion3D) * cos(x * 0.3f - z * 0.4f + mmmFuncion3D * 0.7f);
        case 9:

        {
            float ang = atan2(z, x);
            return sin(r * 1.5f - mmmFuncion3D + ang * 2.0f) / (r * 0.5f + 0.3f);
        }
        case 10:

        {
            float r2 = sqrt((x + 2) * (x + 2) + (z + 2) * (z + 2)) + 0.0001f;
            float r3 = sqrt((x - 2) * (x - 2) + (z - 2) * (z - 2)) + 0.0001f;
            return sin(r - mmmFuncion3D) / (r + 0.1f) * 0.8f + sin(r2 - mmmFuncion3D) / (r2 + 0.1f) * 0.6f + sin(r3 - mmmFuncion3D) / (r3 + 0.1f) * 0.6f;
        }

        case 11:

            return exp(-0.15f * x * x) * exp(-0.08f * z * z) * sin(z * 1.2f - mmmFuncion3D) * 2.5f;

        case 12:

        {
            float g1 = exp(-((x - 2) * (x - 2) + (z - 2) * (z - 2)) / 3.f);
            float g2 = exp(-((x + 2) * (x + 2) + (z - 2) * (z - 2)) / 3.f);
            float g3 = exp(-((x - 2) * (x - 2) + (z + 2) * (z + 2)) / 3.f);
            float g4 = exp(-((x + 2) * (x + 2) + (z + 2) * (z + 2)) / 3.f);
            return 2.f * (g1 - g2 + g3 - g4) + 0.4f * sin(mmmFuncion3D);
        }

        case 13:

        {
            float cx = x * 0.3f, cz = z * 0.3f + sin(mmmFuncion3D) * 0.2f;
            float zr = 0, zi = 0, zr2, zi2;
            int iter = 0;
            for (; iter < 12; ++iter)
            {
                zr2 = zr * zr;
                zi2 = zi * zi;
                if (zr2 + zi2 > 4.f)
                    break;
                zi = 2.f * zr * zi + cz;
                zr = zr2 - zi2 + cx;
            }
            return iter * 0.25f - 1.5f;
        }

        case 14:

        {
            auto S = [&](float dx, float dz)
            {
                float rr = sqrt((x - dx) * (x - dx) + (z - dz) * (z - dz)) + 0.0001f;
                return sin(rr * 1.5f - mmmFuncion3D) / (rr + 0.2f);
            };
            return S(2, 2) + S(-2, 2) + S(2, -2) + S(-2, -2);
        }

        case 15:

        {
            float ang = atan2(z, x);
            float cono = 1.0f / (r * 0.3f + 0.2f);
            return cono * sin(ang * 3.0f - r * 0.8f - mmmFuncion3D) * 1.5f;
        }

        case 16:

        {
            float fx = sin(x * 0.9f + mmmFuncion3D) + sin(x * 1.7f - mmmFuncion3D * 0.6f);
            float fz = sin(z * 0.9f + mmmFuncion3D) + sin(z * 1.7f - mmmFuncion3D * 0.6f);
            return fx * fz * 0.6f;
        }

        case 17:

        {
            float wx = sin(x * 1.1f + mmmFuncion3D);
            float wz = sin(z * 1.1f + mmmFuncion3D * 0.8f);
            float cross = sin((x + z) * 0.7f - mmmFuncion3D * 1.1f);
            return (wx * wx - wz * wz) * 0.7f + cross * 0.5f;
        }

        case 18:

        {
            float frente = sin(z * 0.6f - mmmFuncion3D) * 2.0f;
            float espuma = sin(z * 2.5f - mmmFuncion3D * 1.8f) * 0.25f;
            return (frente + espuma) * exp(-0.05f * x * x);
        }

        case 19:

        {
            float banda = sin(z * 0.6f + mmmFuncion3D * 0.3f);
            float vortex = sin(r * 1.2f - mmmFuncion3D) / (r + 0.5f);
            return banda * 1.2f + vortex * (1.0f - exp(-0.2f * r * r));
        }

        case 20:

        {
            float m1 = sin(x * PI / 4.0f + mmmFuncion3D) * cos(z * PI / 6.0f);
            float m2 = sin(x * PI / 2.0f - mmmFuncion3D * 1.3f) * cos(z * PI / 3.0f);
            float m3 = sin(x * PI / 6.0f + mmmFuncion3D * 0.7f) * sin(z * PI / 4.0f);
            return m1 * 1.2f + m2 * 0.8f + m3 * 0.5f;
        }

        case 21:

        {
            float t1 = sin(x * 0.4f + z * 0.7f - mmmFuncion3D) * cos(x * 0.9f - z * 0.3f + mmmFuncion3D * 0.5f);
            float t2 = cos(x * 0.6f - z * 0.5f + mmmFuncion3D * 0.8f) * sin(x * 0.2f + z * 1.1f - mmmFuncion3D * 0.3f);
            return (t1 + t2) * exp(-0.04f * r * r) * 1.5f;
        }

        case 22:

        {
            float h1 = cos(x * 1.0f + mmmFuncion3D);
            float h2 = cos(x * 0.5f + z * 0.866f + mmmFuncion3D);
            float h3 = cos(x * 0.5f - z * 0.866f + mmmFuncion3D);
            return (h1 + h2 + h3) * 0.6f;
        }

        case 23:

        {
            float P = sin(r * 2.0f - mmmFuncion3D * 1.4f) / (r + 0.3f);
            float S = sin(r * 1.2f - mmmFuncion3D + atan2(z, x)) / (r + 0.3f);
            return P * 1.5f + S * 0.8f;
        }

        case 24:

        {
            float fase = r * 2.5f - mmmFuncion3D * 2.0f;
            return sin(fase) * exp(-0.05f * r) * 2.0f + sin(fase * 2.0f) * exp(-0.05f * r) * 0.4f;
        }

        case 25:

        {
            float t = mmmFuncion3D;
            float cx1 = 2.5f * cos(t), cz1 = 2.5f * sin(t);
            float cx2 = -2.5f * cos(t), cz2 = -2.5f * sin(t);
            float r1 = sqrt((x - cx1) * (x - cx1) + (z - cz1) * (z - cz1)) + 0.0001f;
            float r2 = sqrt((x - cx2) * (x - cx2) + (z - cz2) * (z - cz2)) + 0.0001f;
            return sin(r1 * 2.f - t * 3.f) / (r1 + 0.2f) + sin(r2 * 2.f - t * 3.f) / (r2 + 0.2f);
        }

        case 26:

        {
            float r1 = sqrt((x - 1.5f) * (x - 1.5f) + z * z) + 0.01f;
            float r2 = sqrt((x + 1.5f) * (x + 1.5f) + z * z) + 0.01f;
            return (1.0f / r1 - 1.0f / r2) * cos(mmmFuncion3D * 0.5f) * 0.5f;
        }

        case 27:

        {
            float suma = 0.0f;
            for (int k = 1; k <= 5; ++k)
            {
                float amp = pow(0.65f, k);
                float freq = pow(2.0f, k) * 0.3f;
                suma += amp * sin(freq * x + mmmFuncion3D * k * 0.4f) * sin(freq * z - mmmFuncion3D * k * 0.3f);
            }
            return suma * 1.4f;
        }

        case 28:

        {
            float u = x * 0.5f;
            float v = z * 0.5f + sin(mmmFuncion3D) * 1.5f;
            return -(v + u * sin(u * 0.3f + mmmFuncion3D)) * 0.5f + cos(r - mmmFuncion3D) * 0.3f;
        }

        case 29:

        {
            float colinas = sin(x * 0.4f + mmmFuncion3D * 0.2f) * 0.8f + cos(z * 0.5f - mmmFuncion3D * 0.15f) * 0.6f;
            float corriente = sin(x * 1.3f + z * 0.9f - mmmFuncion3D) * 0.25f;
            return (colinas + corriente) * (1.0f - exp(-0.03f * r * r) * 0.5f);
        }

        case 30:

        {
            float fund = sin(x * 0.5f - mmmFuncion3D) * exp(-0.1f * fabs(z));
            float arm2 = sin(x * 1.0f - mmmFuncion3D * 2.0f) * exp(-0.15f * fabs(z)) * 0.5f;
            float arm3 = sin(x * 1.5f - mmmFuncion3D * 3.0f) * exp(-0.2f * fabs(z)) * 0.25f;
            return fund + arm2 + arm3;
        }

        default:
            return sin(r - mmmFuncion3D) / (r + 0.1f);
        }
    }

    float calcularPolar(float theta, float phi)
    {
        switch (opPolar)
        {
        case 1:
            return 2 + sin(mmmPolar3D * 3) + 0.5f * sin(20 * theta) * sin(20 * phi) * cos(mmmPolar3D * 6);
        case 2:
            return 3 * sin(2 * theta + mmmPolar3D) * sin(phi);
        case 3:
            return 2 + cos(3 * theta + mmmPolar3D);
        case 4:
            return 1 + sin(phi + mmmPolar3D) * cos(theta);
        case 5:
            return 2 * cos(phi + mmmPolar3D) + sin(theta);
        case 6:

            return 1.5f + sin(4 * theta + mmmPolar3D) * cos(3 * phi + mmmPolar3D * 0.5f);
        case 7:

        {
            float R = 2.0f, a = 0.8f;
            return R + a * cos(phi * 6 + mmmPolar3D) * sin(theta * 4 + mmmPolar3D);
        }
        case 8:

            return 2.0f + 0.4f * sin(8 * theta + mmmPolar3D) * sin(6 * phi) + 0.2f * cos(5 * theta - mmmPolar3D) * cos(4 * phi);
        case 9:

            return 1.5f + 0.7f * cos(5 * theta + mmmPolar3D) * sin(phi) + 0.3f * sin(3 * phi + mmmPolar3D * 0.8f);
        case 10:

            return 2.0f + 0.5f * (cos(3 * theta + mmmPolar3D) * sin(2 * phi) + sin(5 * theta - mmmPolar3D) * cos(3 * phi)) * sin(phi);

        case 11:

            return 2.0f + 0.8f * exp(-phi * 1.5f) * sin(8 * theta + mmmPolar3D * 1.2f) + 0.4f * sin(3 * phi - mmmPolar3D);

        case 12:

        {
            float liso = 1.6f + 0.2f * cos(phi * 2.0f);
            float arrug = 0.35f * sin(6 * theta + mmmPolar3D) * sin(phi * phi * 2.0f);
            return liso + arrug;
        }

        case 13:

        {
            float cuello = exp(-4.0f * (phi - PI * 0.5f) * (phi - PI * 0.5f));
            return 2.2f - 1.4f * cuello + 0.3f * sin(mmmPolar3D * 2.0f) * cuello + 0.15f * sin(5 * theta - mmmPolar3D);
        }

        case 14:

        {
            float arm = 0.6f * exp(-phi * 0.8f) * cos(3 * theta - phi * 2.0f - mmmPolar3D);
            return 2.0f + arm + 0.2f * sin(phi * 4.0f + mmmPolar3D * 0.5f);
        }

        case 15:

        {
            float cil = 1.5f + 0.1f * cos(phi * 2.0f);
            float cost = 0.5f * cos(8 * theta + mmmPolar3D * 0.3f) * sin(phi);
            float espina = 0.2f * sin(8 * theta + mmmPolar3D) * sin(phi * 6.0f);
            return cil + cost + espina;
        }

        case 16:

        {
            float jet = 1.8f * exp(-sin(phi) * sin(phi) * 6.0f);
            float disco = 0.5f * sin(phi) * sin(phi);
            float ondas = 0.3f * sin(5 * theta + mmmPolar3D * 2.0f) * sin(phi);
            return jet + disco + ondas;
        }

        case 17:

        {
            float p1 = 0.5f * cos(4 * theta + mmmPolar3D) * cos(4 * phi);
            float p2 = 0.3f * sin(7 * theta - mmmPolar3D * 1.3f) * sin(3 * phi);
            float p3 = 0.2f * cos(2 * theta + phi * 3.0f + mmmPolar3D * 0.7f);
            return 2.0f + p1 + p2 + p3;
        }

        case 18:

        {
            float petalo = 0.9f * pow(sin(phi), 3.0f) * cos(6 * theta + mmmPolar3D);
            float tallo = 1.5f * exp(-sin(phi) * sin(phi) * 3.0f);
            float vena = 0.15f * sin(12 * theta - mmmPolar3D * 2.0f) * sin(phi);
            return 1.2f + petalo + tallo * 0.5f + vena;
        }

        case 19:

        {
            float phi_g = 2.0f * theta + phi * 1.618f;
            float m1 = 0.45f * cos(5 * theta + mmmPolar3D) * sin(3 * phi);
            float m2 = 0.35f * cos(3 * theta - mmmPolar3D * 1.1f) * cos(5 * phi);
            float m3 = 0.25f * sin(2 * theta + phi_g * 0.5f - mmmPolar3D * 0.7f);
            return 2.0f + m1 + m2 + m3;
        }

        case 20:

        {
            float pres = 1.8f + 0.25f * sin(mmmPolar3D);
            float pent = 0.4f * cos(5 * theta) * cos(5 * theta) * sin(phi * phi * 1.5f);
            float hex = 0.3f * cos(6 * phi + mmmPolar3D * 0.4f);
            return pres + pent + hex;
        }

        case 21:

        {
            float Y = sin(4 * phi) * cos(2 * theta + mmmPolar3D);
            float Y2 = cos(4 * phi + 0.5f) * sin(3 * theta - mmmPolar3D * 0.7f);
            return 2.0f + 0.6f * Y + 0.4f * Y2;
        }

        case 22:

        {
            float espiral = 1.5f + phi * 0.4f;
            float estria = 0.3f * sin(12 * phi - mmmPolar3D * 2.0f);
            float labio = 0.25f * cos(theta - mmmPolar3D) * exp(-phi * 0.5f);
            return espiral + estria + labio;
        }

        case 23:

        {
            float rho = 2.5f * sin(phi);
            float s = exp(-rho * 0.3f) * 2.0f;
            float p = rho * exp(-rho * 0.5f) * cos(phi) * cos(theta + mmmPolar3D);
            return s + p * 0.8f + 0.2f * sin(mmmPolar3D * 3.0f);
        }

        case 24:

        {
            float base = 2.0f + 0.7f * cos(phi * 2.0f + mmmPolar3D);
            float vilarc = 0.4f * sin(theta * 2.0f + phi - mmmPolar3D) * cos(theta - phi * 2.0f + mmmPolar3D * 0.5f);
            return base + vilarc;
        }

        case 25:

        {
            float capas = 2.0f + 0.5f * sin(phi * 6.0f + mmmPolar3D) + 0.3f * sin(phi * 12.0f - mmmPolar3D * 1.5f) + 0.15f * sin(phi * 18.0f + mmmPolar3D * 0.7f);
            return capas + 0.3f * cos(2 * theta + mmmPolar3D * 0.5f) * sin(phi);
        }

        case 26:

        {
            float ala = pow(sin(2 * theta), 2.0f) * pow(sin(phi), 1.5f);
            float aleteo = 1.0f + 0.5f * sin(mmmPolar3D * 2.0f);
            float vena = 0.2f * sin(8 * theta + mmmPolar3D) * sin(3 * phi);
            return 1.5f + ala * aleteo + vena;
        }

        case 27:

        {
            float cuerpo = 2.0f - 0.3f * cos(phi * 2.0f);
            float segm = 0.4f * cos(8 * phi + mmmPolar3D * 0.2f);
            float patas = 0.3f * sin(4 * theta + mmmPolar3D) * exp(-pow(phi - PI * 0.5f, 2.0f) * 2.0f);
            return cuerpo + segm + patas;
        }

        case 28:

        {
            float piram = 1.8f * (1.0f - phi / PI) + 0.3f;
            float cara = 0.5f * fabs(cos(3 * theta + mmmPolar3D * 0.2f)) * sin(phi);
            float filo = 0.2f * pow(cos(6 * theta), 4.0f) * sin(phi);
            return piram + cara + filo;
        }

        case 29:

        {
            float polar = 0.6f * exp(-pow(phi - PI * 0.3f, 2.0f) * 4.0f) + 0.6f * exp(-pow(phi - PI * 0.7f, 2.0f) * 4.0f);
            float swirl = 0.4f * sin(3 * theta - phi * 1.5f - mmmPolar3D * 1.5f);
            float raf = 0.2f * sin(7 * theta + mmmPolar3D * 2.5f) * sin(phi);
            return 2.0f + polar + swirl + raf;
        }

        case 30:

        {
            float m1 = sin(2 * theta + mmmPolar3D) * sin(2 * phi) * 0.50f;
            float m2 = sin(3 * theta - mmmPolar3D * 0.9f) * sin(3 * phi) * 0.40f;
            float m3 = cos(4 * theta + mmmPolar3D * 1.1f) * sin(4 * phi) * 0.30f;
            float m4 = cos(5 * theta - mmmPolar3D * 0.7f) * sin(5 * phi) * 0.20f;
            float m5 = sin(6 * theta + mmmPolar3D * 0.5f) * sin(6 * phi) * 0.15f;
            return 2.0f + m1 + m2 + m3 + m4 + m5;
        }

        default:
            return 2 + sin(mmmPolar3D * 3) + 0.5f * sin(20 * theta) * sin(20 * phi) * cos(mmmPolar3D * 6);
        }
    }

    void graficarHelice()
    {
        float t, x, y, z;
        float px, py;
        float var = 0.05f;

        bool primerPunto = true;

        for (t = 0; t <= 6 * PI; t += var)
        {
            x = sin(t + mmmFuncion3D);
            y = cos(t + mmmFuncion3D);
            z = 0.2f * t;

            Rotar(x, y, z, px, py);

            if (px < xc - xa || px > xc + xa || py < yc - xa || py > yc + xa)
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
            {
                LineTo(hdc, (int)px, (int)py);
            }
        }
    }

    void GraficarEjes() override
    {
        float px, py;
        float tam = Rx;

        SetBkMode(hdc, TRANSPARENT);

        HRGN RegionDelimitada = CreateRectRgn(xc - xa, yc - xa, xc + xa, yc + xa);
        SelectClipRgn(hdc, RegionDelimitada);

        HPEN penX = CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
        HPEN penAnterior = (HPEN)SelectObject(hdc, penX);

        Rotar(-tam, 0, 0, px, py);
        MoveToEx(hdc, (int)px, (int)py, nullptr);
        Rotar(tam, 0, 0, px, py);
        LineTo(hdc, (int)px, (int)py);

        HPEN penY = CreatePen(PS_SOLID, 1, RGB(0, 180, 0));
        SelectObject(hdc, penY);
        DeleteObject(penX);
        Rotar(0, -tam, 0, px, py);
        MoveToEx(hdc, (int)px, (int)py, nullptr);
        Rotar(0, tam, 0, px, py);
        LineTo(hdc, (int)px, (int)py);

        HPEN penZ = CreatePen(PS_SOLID, 1, RGB(0, 0, 255));
        SelectObject(hdc, penZ);
        DeleteObject(penY);
        Rotar(0, 0, -tam, px, py);
        MoveToEx(hdc, (int)px, (int)py, nullptr);
        Rotar(0, 0, tam, px, py);
        LineTo(hdc, (int)px, (int)py);

        SelectObject(hdc, penAnterior);
        DeleteObject(penZ);

        Rotar(tam + 0.5f, 0, 0, px, py);
        TextOut(hdc, (int)px, (int)py, "X", 1);

        Rotar(0, tam + 0.5f, 0, px, py);
        TextOut(hdc, (int)px, (int)py, "Y", 1);

        Rotar(0, 0, tam + 0.5f, px, py);
        TextOut(hdc, (int)px, (int)py, "Z", 1);

        SelectClipRgn(hdc, nullptr);
        DeleteObject(RegionDelimitada);

        SetBkMode(hdc, OPAQUE);
    }

    void Rotar(float x, float y, float z, float &px, float &py)
    {

        float x1 = x * cos(radianes_z) - y * sin(radianes_z);
        float y1 = x * sin(radianes_z) + y * cos(radianes_z);
        float z1 = z;

        float y2 = y1 * cos(radianes_x) - z1 * sin(radianes_x);
        float z2 = y1 * sin(radianes_x) + z1 * cos(radianes_x);
        float x2 = x1;

        float z3 = z2 * cos(radianes_y) - x2 * sin(radianes_y);
        float x3 = z2 * sin(radianes_y) + x2 * cos(radianes_y);
        float y3 = y2;

        float x2d = x3 - z3;

        float y2d = y3 - (x3 + z3) / 2;

        px = xc + x2d * xa / Rx;
        py = yc - y2d * xa / Rx;
    }

    COLORREF colorAltura(double t)
    {
        t = (t < 0.0) ? 0.0 : (t > 1.0 ? 1.0 : t);
        double r, g, b;
        if (t < 0.25)
        {
            double s = t / 0.25;
            r = 0;
            g = s * 200;
            b = 200;
        }
        else if (t < 0.5)
        {
            double s = (t - 0.25)/0.25;
            r = 0;
            g = 200;
            b = 200 - s*200;
        }
        else if (t < 0.75)
        {
            double s = (t - 0.5) /0.25;
            r = s * 220;
            g = 200;
            b = 0;
        }
        else
        {
            double s = (t - 0.75)/0.25;
            r = 220;
            g = 200 - s*200;
            b = 0;
        }
        return RGB((int)r, (int)g, (int)b);
    }

    void graficarFunciones3D()
    {
        float xini = -Rx / fun3d_divisor;
        float xfin =  Rx / fun3d_divisor;

        int N = (int)((xfin - xini) / fun3d_var);
        if (N < 2) N = 2;

        static float valorY[200][200];
        static float px[200][200], py[200][200], profZ[200][200];

        float ymin =  1e18f, ymax = -1e18f;

        for (int i = 0; i <= N; i++)
            for (int j = 0; j <= N; j++)
            {
                float x = xini + i * fun3d_var;
                float z = xini + j * fun3d_var;

                float y = calcularFuncion(x, z);
                valorY[i][j] = y;

                if (y < ymin) ymin = y;
                if (y > ymax) ymax = y;
            }

        if (ymax == ymin) ymax = ymin + 1.0f;

        for (int i = 0; i <= N; i++)
            for (int j = 0; j <= N; j++)
            {
                float xi = xini + i * fun3d_var;
                float zi = xini + j * fun3d_var;
                float yi = valorY[i][j];

                float opx, opy;
                Rotar(xi, yi, zi, opx, opy);

                px[i][j] = opx;
                py[i][j] = opy;

                float x1 = xi * cosf(radianes_z) - yi * sinf(radianes_z);
                float y1 = xi * sinf(radianes_z) + yi * cosf(radianes_z);
                float z1 = zi;

                float y2 = y1 * cosf(radianes_x) - z1 * sinf(radianes_x);
                float z2 = y1 * sinf(radianes_x) + z1 * cosf(radianes_x);
                float x2 = x1;

                float z3 = z2 * cosf(radianes_y) - x2 * sinf(radianes_y);
                profZ[i][j] = z3;
            }

        struct Cara
        {
            int i, j;
            float d;
        };
        static Cara caras[40000];
        int nCaras = 0;

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
            {
                float d = (profZ[i][j] + profZ[i+1][j] +
                           profZ[i][j+1] + profZ[i+1][j+1]) * 0.25f;

                caras[nCaras++] = { i, j, d };
            }

        for (int a = 0; a < nCaras - 1; a++)
            for (int b = a + 1; b < nCaras; b++)
                if (caras[b].d < caras[a].d)
                {
                    Cara tmp = caras[a];
                    caras[a] = caras[b];
                    caras[b] = tmp;
                }

        for (int q = 0; q < nCaras; q++)
        {
            int i = caras[q].i;
            int j = caras[q].j;

            float ym = (valorY[i][j] + valorY[i+1][j] +
                        valorY[i][j+1] + valorY[i+1][j+1]) * 0.25f;

            double t = (double)(ym - ymin) / (double)(ymax - ymin);
            COLORREF col = colorAltura(t);

            float dx1 = px[i+1][j] - px[i][j];
            float dy1 = py[i+1][j] - py[i][j];
            float dx2 = px[i][j+1] - px[i][j];
            float dy2 = py[i][j+1] - py[i][j];

            float area = fabsf(dx1 * dy2 - dy1 * dx2);
            double brillo = 0.55 + 0.45 * (area / 300.0f < 1.0f ? area / 300.0f : 1.0f);

            COLORREF cFinal = RGB(
                                  (int)(GetRValue(col) * brillo),
                                  (int)(GetGValue(col) * brillo),
                                  (int)(GetBValue(col) * brillo));

            POINT pts[4] =
            {
                { (LONG)px[i][j],     (LONG)py[i][j]     },
                { (LONG)px[i+1][j],   (LONG)py[i+1][j]   },
                { (LONG)px[i+1][j+1], (LONG)py[i+1][j+1] },
                { (LONG)px[i][j+1],   (LONG)py[i][j+1]   }
            };

            HBRUSH hBrocha = CreateSolidBrush(cFinal);
            HPEN   hLapiz  = CreatePen(PS_SOLID, 1,
                                       RGB(GetRValue(cFinal)/2,
                                           GetGValue(cFinal)/2,
                                           GetBValue(cFinal)/2));

            HBRUSH oldB = (HBRUSH)SelectObject(hdc, hBrocha);
            HPEN   oldP = (HPEN)SelectObject(hdc, hLapiz);

            Polygon(hdc, pts, 4);

            SelectObject(hdc, oldB);
            SelectObject(hdc, oldP);
            DeleteObject(hBrocha);
            DeleteObject(hLapiz);
        }
    }

    void graficarPolar3D()
    {
        const int NT = 60;
        const int NP = 40;

        float limTheta = pol3d_multTheta * PI;
        float limPhi   = pol3d_multPhi   * PI;

        float dTheta = limTheta / NT;
        float dPhi   = limPhi   / NP;

        static float vx[61][41], vy[61][41], vz[61][41], vr[61][41];
        float rmax = 0.01f;

        for (int i = 0; i <= NT; i++)
            for (int j = 0; j <= NP; j++)
            {
                float theta = i * dTheta;
                float phi   = j * dPhi;
                float rho   = calcularPolar(theta, phi);
                if (rho < 0.0f) rho = 0.0f;
                vr[i][j] = rho;
                vx[i][j] = rho * sinf(phi) * cosf(theta);
                vy[i][j] = rho * cosf(phi);
                vz[i][j] = rho * sinf(phi) * sinf(theta);
                if (rho > rmax) rmax = rho;
            }

        static float ppx[61][41], ppy[61][41], ppz[61][41];
        for (int i = 0; i <= NT; i++)
            for (int j = 0; j <= NP; j++)
            {
                float escala = Rx / fun3d_divisor / rmax;
                float xi = vx[i][j] * escala;
                float yi = vy[i][j] * escala;
                float zi = vz[i][j] * escala;

                float opx, opy;
                Rotar(xi, yi, zi, opx, opy);
                ppx[i][j] = opx;
                ppy[i][j] = opy;

                float x1 = xi * cosf(radianes_z) - yi * sinf(radianes_z);
                float y1 = xi * sinf(radianes_z) + yi * cosf(radianes_z);
                float z1 = zi;
                float y2 = y1 * cosf(radianes_x) - z1 * sinf(radianes_x);
                float z2 = y1 * sinf(radianes_x) + z1 * cosf(radianes_x);
                float x2 = x1;
                ppz[i][j] = z2 * cosf(radianes_y) - x2 * sinf(radianes_y);
            }

        struct Cara
        {
            int i, j;
            float d;
        };
        static Cara caras[60 * 40];
        int nCaras = 0;
        for (int i = 0; i < NT; i++)
            for (int j = 0; j < NP; j++)
            {
                int ni = (i + 1) % (NT + 1);
                float d = (ppz[i][j] + ppz[ni][j] + ppz[i][j+1] + ppz[ni][j+1]) * 0.25f;
                caras[nCaras++] = { i, j, d };
            }
        for (int a = 0; a < nCaras - 1; a++)
            for (int b = a + 1; b < nCaras; b++)
                if (caras[b].d < caras[a].d)
                {
                    Cara tmp = caras[a];
                    caras[a] = caras[b];
                    caras[b] = tmp;
                }

        for (int q = 0; q < nCaras; q++)
        {
            int i  = caras[q].i, j = caras[q].j;
            int ni = (i + 1) % (NT + 1);

            float rm = (vr[i][j] + vr[ni][j] + vr[i][j+1] + vr[ni][j+1]) * 0.25f;
            double t  = (double)(rm / rmax);
            COLORREF col = colorAltura(t);

            float dx1 = ppx[ni][j]  - ppx[i][j],  dy1 = ppy[ni][j]  - ppy[i][j];
            float dx2 = ppx[i][j+1] - ppx[i][j],  dy2 = ppy[i][j+1] - ppy[i][j];
            float area = fabsf(dx1 * dy2 - dy1 * dx2);
            double brillo = 0.55 + 0.45 * (area / 300.0f < 1.0f ? area / 300.0f : 1.0f);

            COLORREF cFinal = RGB(
                                  (int)(GetRValue(col) * brillo),
                                  (int)(GetGValue(col) * brillo),
                                  (int)(GetBValue(col) * brillo));

            POINT pts[4] =
            {
                { (LONG)ppx[i][j],    (LONG)ppy[i][j]    },
                { (LONG)ppx[ni][j],   (LONG)ppy[ni][j]   },
                { (LONG)ppx[ni][j+1], (LONG)ppy[ni][j+1] },
                { (LONG)ppx[i][j+1],  (LONG)ppy[i][j+1]  }
            };

            HBRUSH hBrocha  = CreateSolidBrush(cFinal);
            HPEN   hLapiz   = CreatePen(PS_SOLID, 1, RGB(GetRValue(cFinal)/2, GetGValue(cFinal)/2, GetBValue(cFinal)/2));
            HBRUSH hBrochaAnterior = (HBRUSH)SelectObject(hdc, hBrocha);
            HPEN   hLapizAnterior  = (HPEN)  SelectObject(hdc, hLapiz);

            Polygon(hdc, pts, 4);

            SelectObject(hdc, hBrochaAnterior);
            SelectObject(hdc, hLapizAnterior);
            DeleteObject(hBrocha);
            DeleteObject(hLapiz);
        }
    }

    void grafCubo()
    {
        Puntos m[8] =
        {
            {-Rx / fun3d_divisor, -Rx / fun3d_divisor, -Rx / fun3d_divisor},
            {Rx / fun3d_divisor, -Rx / fun3d_divisor, -Rx / fun3d_divisor},
            {Rx / fun3d_divisor, Rx / fun3d_divisor, -Rx / fun3d_divisor},
            {-Rx / fun3d_divisor, Rx / fun3d_divisor, -Rx / fun3d_divisor},

            {-Rx / fun3d_divisor, -Rx / fun3d_divisor, Rx / fun3d_divisor},
            {Rx / fun3d_divisor, -Rx / fun3d_divisor, Rx / fun3d_divisor},
            {Rx / fun3d_divisor, Rx / fun3d_divisor, Rx / fun3d_divisor},
            {-Rx / fun3d_divisor, Rx / fun3d_divisor, Rx / fun3d_divisor},
        };

        float px[8], py[8];

        for (int i = 0; i < 8; i++)
            Rotar(m[i].x, m[i].y, m[i].z, px[i], py[i]);

        MoveToEx(hdc, px[0], py[0], nullptr);
        for (int i = 1; i < 4; i++)
            LineTo(hdc, px[i], py[i]);
        LineTo(hdc, px[0], py[0]);

        MoveToEx(hdc, px[4], py[4], nullptr);
        for (int i = 5; i < 8; i++)
            LineTo(hdc, px[i], py[i]);
        LineTo(hdc, px[4], py[4]);

        for (int i = 0; i < 4; i++)
        {
            MoveToEx(hdc, px[i], py[i], nullptr);
            LineTo(hdc, px[i + 4], py[i + 4]);
        }
    }

public:
    static const char *nombresFun3D[];
    static const char *nombresPolar3D[];
    static const int totalFun3D;
    static const int totalPol3D;

    Grafico3D() : radianes_x(0.0f), radianes_y(0.0f), radianes_z(0.0f), Rotar_AutomaticoFunc(false),
        Rotar_AutomaticoPol(false), velocidad_rotacion_automatica(0.01f),
        fun3d_var(0.15f), fun3d_divisor(3.0f), pol3d_varTheta(0.1f), pol3d_varPhi(0.1f),
        pol3d_multTheta(2.0f), pol3d_multPhi(1.0f), pol3d_varPhi2(0.15f), pol3d_multTheta2(8.0f),
        configurandoFuncion(false), configurandoPolar(false)
    {
        setAngulos(0.0f, 0.0f, 0.0f);
    }

    void Graficar()
    {
        GraficarEjes();

        if (modo == FUNC)
            graficarFunciones3D();
        if (modo == POLAR)
            graficarPolar3D();

        grafCubo();
    }

    void setAngulos(float gx, float gy, float gz)
    {
        radianes_x = gx * PI / 180.0f;
        radianes_y = gy * PI / 180.0f;
        radianes_z = gz * PI / 180.0f;
    }

    void Animar() override
    {
        if (modo == FUNC)
            mmmFuncion3D += 0.05f;
        if (modo == POLAR)
            mmmPolar3D += 0.05f;

        if (Rotar_AutomaticoFunc)
        {
            radianes_y -= velocidad_rotacion_automatica;
            radianes_x -= velocidad_rotacion_automatica;
            radianes_z -= velocidad_rotacion_automatica;
        }

        if (Rotar_AutomaticoPol)
        {
            radianes_y -= velocidad_rotacion_automatica;
            radianes_x -= velocidad_rotacion_automatica;
            radianes_z -= velocidad_rotacion_automatica;
        }
    }

    Modo retModo()
    {
        return modo;
    }

    void sumarAngulos(float xx, float yy, float zz)
    {
        radianes_x += xx;
        radianes_y += yy;
        radianes_z += zz;
    }

    void setOpFun(int op)
    {
        opFun = op;
    }
    void setOpPolar(int op)
    {
        opPolar = op;
    }

    void setRotarAutomaticoFunc(bool Rotar_AutomaticoFunc)
    {
        this->Rotar_AutomaticoFunc = Rotar_AutomaticoFunc;
    }

    void setRotarAutomaticoPol(bool Rotar_AutomaticoPol)
    {
        this->Rotar_AutomaticoPol = Rotar_AutomaticoPol;
    }

    bool getRotar_AutomaticoFunc()
    {
        return Rotar_AutomaticoFunc;
    }

    bool getRotar_AutomaticoPol()
    {
        return Rotar_AutomaticoPol;
    }

    void setFun3dVar(float v)
    {
        fun3d_var = std::max(0.01f, v);
    }
    void setFun3dDivisor(float v)
    {
        fun3d_divisor = std::max(0.1f, v);
    }

    void setPol3dVarTheta(float v)
    {
        pol3d_varTheta = std::max(0.01f, v);
    }
    void setPol3dVarPhi(float v)
    {
        pol3d_varPhi = std::max(0.01f, v);
    }
    void setPol3dMultTheta(float v)
    {
        pol3d_multTheta = std::max(0.1f, v);
    }
    void setPol3dMultPhi(float v)
    {
        pol3d_multPhi = std::max(0.1f, v);
    }
    void setPol3dVarPhi2(float v)
    {
        pol3d_varPhi2 = std::max(0.01f, v);
    }
    void setPol3dMultTheta2(float v)
    {
        pol3d_multTheta2 = std::max(0.1f, v);
    }

    float getFun3dVar()
    {
        return fun3d_var;
    }
    float getFun3dDivisor()
    {
        return fun3d_divisor;
    }
    float getPol3dVarTheta()
    {
        return pol3d_varTheta;
    }
    float getPol3dVarPhi()
    {
        return pol3d_varPhi;
    }
    float getPol3dMultTheta()
    {
        return pol3d_multTheta;
    }
    float getPol3dMultPhi()
    {
        return pol3d_multPhi;
    }
    float getPol3dVarPhi2()
    {
        return pol3d_varPhi2;
    }
    float getPol3dMultTheta2()
    {
        return pol3d_multTheta2;
    }

    void setConfiguracionFuncion3D(float fun3d_var, float fun3d_divisor)
    {
        this->fun3d_var = fun3d_var;
        this->fun3d_divisor = fun3d_divisor;
    }

    void setConfiguracionPolar3D(float pol3d_varTheta, float pol3d_varPhi, float pol3d_multTheta, float pol3d_multPhi,
                                 float pol3d_varPhi2, float pol3d_multTheta2)
    {
        this->pol3d_varTheta = pol3d_varTheta;
        this->pol3d_varPhi = pol3d_varPhi;
        this->pol3d_multTheta = pol3d_multTheta;
        this->pol3d_multPhi = pol3d_multPhi;
        this->pol3d_varPhi2 = pol3d_varPhi2;
        this->pol3d_multTheta2 = pol3d_multTheta2;
    }

    bool retConfigurandoFuncion()
    {
        return configurandoFuncion;
    }

    bool retConfigurandoPolar()
    {
        return configurandoPolar;
    }

    void setConfiFuncion(bool configurandoFuncion)
    {
        this->configurandoFuncion = configurandoFuncion;
    }

    void setConfiPolar(bool configurandoPolar)
    {
        this->configurandoPolar = configurandoPolar;
    }

    ~Grafico3D() {}
};

inline const char *Grafico3D::nombresFun3D[] =
{
    "1. Sinc", "2. Sin x Cos", "3. Cos Radial",
    "4. Silla de Montar", "5. Sin + Sin", "6. Lago",
    "7. Volcan", "8. Duna", "9. Espiral Energia",
    "10. Coral", "11. Manta Raya", "12. Cuenca de Caos",
    "13. Fractal Mandelbrot", "14. Diamante Interferencia", "15. Tornado",
    "16. Cristal Cuadrado", "17. Laberinto de Valles", "18. Tsunami",
    "19. Ojos de Jupiter", "20. Cuerdas Cuanticas", "21. Nebula",
    "22. Panal Hexagonal", "23. Terremoto", "24. Gota de Lluvia",
    "25. Pulsar Binario", "26. Campo de Dipolo", "27. Acordeon Fractal",
    "28. Pliegue Catastrofico", "29. Lecho Marino", "30. Organo de Tubos"
};

inline const char *Grafico3D::nombresPolar3D[] =
{
    "1. Erizo", "2. Rosa 3D", "3. Calabaza",
    "4. Gota", "5. Espiral 3D", "6. Flor 3D",
    "7. Toroide", "8. Cerebro", "9. Estrella de Mar",
    "10. Cristal", "11. Medusa", "12. Capullo",
    "13. Agujero de Gusano", "14. Galaxia Espiral", "15. Cactus",
    "16. Quasar", "17. Patron Emergente", "18. Lirio de Mar",
    "19. Icosaedro Vibrante", "20. Balon", "21. Chladni Esfera",
    "22. Turritella", "23. Orbital Cuantico", "24. Toroide Villarceau",
    "25. Capas Nucleares", "26. Mariposa 3D", "27. Tardigrado",
    "28. Mineral Cuartico", "29. Viento Solar", "30. Arpa Cosmica"
};

inline const int Grafico3D::totalFun3D = sizeof(nombresFun3D) / sizeof(nombresFun3D[0]);
inline const int Grafico3D::totalPol3D = sizeof(nombresPolar3D) / sizeof(nombresPolar3D[0]);

#endif

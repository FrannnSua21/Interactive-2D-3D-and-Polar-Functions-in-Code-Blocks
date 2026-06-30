#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <math.h>
#include <time.h>
#include <algorithm>
#include <iostream>
#include <windowsx.h>
#include <float.h>
#include "resource.h"

#include "DoubleBuffer.h"
#include "Grafico2D.h"
#include "Grafico3D.h"

#define PI 3.14159265359

HINSTANCE hInst;

Grafico2D g2d;
Grafico3D g3d;

DoubleBuffer db;

bool es2D, activarMouse;

int modoActual;
float aumentarL;

float aumentar = 0.5f;

float deltaVar3D = 0.01f;
float deltaDivF3D = 0.5f;

float deltaPasoAngulo = 0.01f;
float deltaMultAngulo = 0.5f;

void DesactivarModos(HWND hwnd)
{
    CheckDlgButton(hwnd, MODO_2D_FUNC, BST_UNCHECKED);
    CheckDlgButton(hwnd, MODO_2D_POLAR, BST_UNCHECKED);
    CheckDlgButton(hwnd, MODO_3D_FUNC, BST_UNCHECKED);
    CheckDlgButton(hwnd, MODO_3D_POLAR, BST_UNCHECKED);
}

void ResetCombo(HWND hwndDlg, int comboID)
{
    SendDlgItemMessage(hwndDlg, comboID, CB_SETCURSEL, 0, 0);
}

static void SetDlgFloat(HWND hwnd, int id, float val)
{
    char buf[32];
    sprintf(buf, "%.2f", val);
    SetDlgItemText(hwnd, id, buf);
}

BOOL CALLBACK DlgMain(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        es2D = true;
        activarMouse = true;

        modoActual = 0;
        aumentarL = 0.5f;

        CheckDlgButton(hwndDlg, MODO_2D_FUNC, BST_CHECKED);
        SetTimer(hwndDlg, 11, 16, nullptr);

        for (int i = 0; i < Grafico2D::totalFun2D; i++)
            SendDlgItemMessage(hwndDlg, COMBO_FUNC_2D, CB_ADDSTRING, 0, (LPARAM)Grafico2D::nombresFun2D[i]);
        SendDlgItemMessage(hwndDlg, COMBO_FUNC_2D, CB_SETCURSEL, 0, 0);

        for (int i = 0; i < Grafico2D::totalPol2D; i++)
            SendDlgItemMessage(hwndDlg, COMBO_POLAR_2D, CB_ADDSTRING, 0, (LPARAM)Grafico2D::nombresPolar2D[i]);
        SendDlgItemMessage(hwndDlg, COMBO_POLAR_2D, CB_SETCURSEL, 0, 0);

        for (int i = 0; i < Grafico3D::totalFun3D; i++)
            SendDlgItemMessage(hwndDlg, COMBO_FUNC_3D, CB_ADDSTRING, 0, (LPARAM)Grafico3D::nombresFun3D[i]);
        SendDlgItemMessage(hwndDlg, COMBO_FUNC_3D, CB_SETCURSEL, 0, 0);

        for (int i = 0; i < Grafico3D::totalPol3D; i++)
            SendDlgItemMessage(hwndDlg, COMBO_POLAR_3D, CB_ADDSTRING, 0, (LPARAM)Grafico3D::nombresPolar3D[i]);
        SendDlgItemMessage(hwndDlg, COMBO_POLAR_3D, CB_SETCURSEL, 0, 0);
    }
        return TRUE;

    case WM_PAINT:
    {
        PAINTSTRUCT fr;
        HDC hdc = BeginPaint(hwndDlg, &fr);
        RECT rect;
        GetClientRect(hwndDlg, &rect);

        HDC hdcMemoria = db.Iniciar(hdc, hwndDlg);

        float xc = rect.right / 2;
        float yc = rect.bottom / 2;

        float ax = xc / 1.719;

        char buf[32];

        GetDlgItemText(hwndDlg, EDITAR_AMPLITUD, buf, sizeof(buf));
        float Amplitud = atof(buf);
        GetDlgItemText(hwndDlg, EDITAR_FRECUENCIA, buf, sizeof(buf));
        float Frecuencia = atof(buf);
        GetDlgItemText(hwndDlg, EDITAR_DESFASE, buf, sizeof(buf));
        float Desfase = atof(buf);
        GetDlgItemText(hwndDlg, EDITAR_DESPLAZAMIENTO, buf, sizeof(buf));
        float Desplazamiento = atof(buf);
        GetDlgItemText(hwndDlg, EDITAR_RANGO, buf, sizeof(buf));
        float RangoXX = atof(buf);

        GetDlgItemText(hwndDlg, EDITAR_FUN3D_VAR, buf, sizeof(buf));
        float fun3dVar = atof(buf);
        if (fun3dVar > 0.001f)
            g3d.setFun3dVar(fun3dVar);

        GetDlgItemText(hwndDlg, EDITAR_FUN3D_DIV, buf, sizeof(buf));
        float fun3dDiv = atof(buf);
        if (fun3dDiv > 0.01f)
            g3d.setFun3dDivisor(fun3dDiv);

        GetDlgItemText(hwndDlg, EDITAR_POL3D_VARTHETA, buf, sizeof(buf));
        float varTheta = atof(buf);
        if (varTheta > 0.001f)
            g3d.setPol3dVarTheta(varTheta);

        GetDlgItemText(hwndDlg, EDITAR_POL3D_VARPHI, buf, sizeof(buf));
        float varPhi = atof(buf);
        if (varPhi > 0.001f)
            g3d.setPol3dVarPhi(varPhi);

        GetDlgItemText(hwndDlg, EDITAR_POL3D_MULTHETA, buf, sizeof(buf));
        float multTheta = atof(buf);
        if (multTheta > 0.01f)
            g3d.setPol3dMultTheta(multTheta);

        GetDlgItemText(hwndDlg, EDITAR_POL3D_MULTPHI, buf, sizeof(buf));
        float multPhi = atof(buf);
        if (multPhi > 0.01f)
            g3d.setPol3dMultPhi(multPhi);

        GetDlgItemText(hwndDlg, EDITAR_POL3D_VARPHI2, buf, sizeof(buf));
        float varPhi2 = atof(buf);
        if (varPhi2 > 0.001f)
            g3d.setPol3dVarPhi2(varPhi2);

        GetDlgItemText(hwndDlg, EDITAR_POL3D_MULTHETA2, buf, sizeof(buf));
        float multTheta2 = atof(buf);
        if (multTheta2 > 0.01f)
            g3d.setPol3dMultTheta2(multTheta2);

        if (es2D)
        {
            g2d.setHDC(hdcMemoria);
            g2d.setCentro(xc, yc);
            g2d.setTamanio(ax);
            g2d.IngresarRango(RangoXX);

            g2d.Graficar();
        }
        else
        {
            g3d.setHDC(hdcMemoria);
            g3d.setCentro(xc, yc);
            g3d.setTamanio(ax);
            g3d.IngresarRango(RangoXX);

            g3d.Graficar();
        }

        db.Dibujar(hdc);
        db.Eliminar();

        EndPaint(hwndDlg, &fr);
    }
        return TRUE;

    case WM_MOUSEMOVE:
    {
        static long ultimoX = 0;
        static long ultimoY = 0;

        long px = GET_X_LPARAM(lParam);
        long py = GET_Y_LPARAM(lParam);

        if (!activarMouse)
        {
            float valor = 0.009;

            if (px > ultimoX)
                g3d.sumarAngulos(0.0f, valor, 0.0f);
            else if (px < ultimoX)
                g3d.sumarAngulos(0.0f, -valor, 0.0f);

            if (py > ultimoY)
                g3d.sumarAngulos(valor, 0.0f, 0.0f);
            else if (py < ultimoY)
                g3d.sumarAngulos(-valor, 0.0f, 0.0f);
        }

        ultimoX = px;
        ultimoY = py;
    }
        return TRUE;

    case WM_TIMER:
    {
        if (es2D)
            g2d.Animar();
        else
            g3d.Animar();

        RECT recD = g2d.retRECT();
        InvalidateRect(hwndDlg, &recD, false);
    }
        return TRUE;

    case WM_CLOSE:
    {
        KillTimer(hwndDlg, 11);
        EndDialog(hwndDlg, 0);
    }
        return TRUE;

    case WM_COMMAND:
    {
        if (HIWORD(wParam) == CBN_SELCHANGE)
        {
            int idx = SendDlgItemMessage(hwndDlg, LOWORD(wParam), CB_GETCURSEL, 0, 0) + 1;

            if (LOWORD(wParam) == COMBO_FUNC_2D)
            {
                g2d.setOpFun(idx);
                g2d.setModo(FUNC);
                es2D = true;

                ResetCombo(hwndDlg, COMBO_FUNC_3D);
                ResetCombo(hwndDlg, COMBO_POLAR_3D);
                ResetCombo(hwndDlg, COMBO_POLAR_2D);

                DesactivarModos(hwndDlg);
                CheckDlgButton(hwndDlg, MODO_2D_FUNC, BST_CHECKED);
            }

            if (LOWORD(wParam) == COMBO_POLAR_2D)
            {
                g2d.setOpPolar(idx);
                g2d.setModo(POLAR);
                es2D = true;

                ResetCombo(hwndDlg, COMBO_FUNC_3D);
                ResetCombo(hwndDlg, COMBO_POLAR_3D);
                ResetCombo(hwndDlg, COMBO_FUNC_2D);

                DesactivarModos(hwndDlg);
                CheckDlgButton(hwndDlg, MODO_2D_POLAR, BST_CHECKED);
            }

            if (LOWORD(wParam) == COMBO_FUNC_3D)
            {
                if (g3d.getRotar_AutomaticoPol())
                {
                    g3d.setAngulos(0.0f, 0.0f, 0.0f);
                    g3d.setRotarAutomaticoPol(false);
                }

                if (!g3d.getRotar_AutomaticoFunc())
                    g3d.setAngulos(0.0f, 0.0f, 0.0f);

                g3d.setOpFun(idx);
                g3d.setModo(FUNC);
                es2D = false;

                ResetCombo(hwndDlg, COMBO_POLAR_2D);
                ResetCombo(hwndDlg, COMBO_POLAR_3D);
                ResetCombo(hwndDlg, COMBO_FUNC_2D);

                DesactivarModos(hwndDlg);
                CheckDlgButton(hwndDlg, MODO_3D_FUNC, BST_CHECKED);

                if (g3d.getRotar_AutomaticoFunc())
                    CheckDlgButton(hwndDlg, OPCION_ROTAR_AUTO, BST_CHECKED);
                else
                    CheckDlgButton(hwndDlg, OPCION_ROTAR_AUTO, BST_UNCHECKED);
            }

            if (LOWORD(wParam) == COMBO_POLAR_3D)
            {
                if (g3d.getRotar_AutomaticoFunc())
                {
                    g3d.setAngulos(0.0f, 0.0f, 0.0f);
                    g3d.setRotarAutomaticoFunc(false);
                }

                if (!g3d.getRotar_AutomaticoPol())
                    g3d.setAngulos(0.0f, 0.0f, 0.0f);

                g3d.setOpPolar(idx);
                g3d.setModo(POLAR);
                es2D = false;

                ResetCombo(hwndDlg, COMBO_FUNC_3D);
                ResetCombo(hwndDlg, COMBO_POLAR_2D);
                ResetCombo(hwndDlg, COMBO_FUNC_2D);

                DesactivarModos(hwndDlg);
                CheckDlgButton(hwndDlg, MODO_3D_POLAR, BST_CHECKED);

                if (g3d.getRotar_AutomaticoPol())
                    CheckDlgButton(hwndDlg, OPCION_ROTAR_AUTO, BST_CHECKED);
                else
                    CheckDlgButton(hwndDlg, OPCION_ROTAR_AUTO, BST_UNCHECKED);
            }
        }

        switch (LOWORD(wParam))
        {
        case MODO_2D_FUNC:
        {
            DesactivarModos(hwndDlg);
            CheckDlgButton(hwndDlg, MODO_2D_FUNC, BST_CHECKED);
            modoActual = MODO_2D_FUNC;

            g2d.setModo(FUNC);
            g2d.setOpFun(1);
            ResetCombo(hwndDlg, COMBO_FUNC_2D);

            es2D = true;

            g3d.setRotarAutomaticoFunc(false);
            g3d.setRotarAutomaticoPol(false);

            ResetCombo(hwndDlg, COMBO_POLAR_2D);
            ResetCombo(hwndDlg, COMBO_POLAR_3D);
            ResetCombo(hwndDlg, COMBO_FUNC_3D);

            CheckDlgButton(hwndDlg, OPCION_ROTAR_AUTO, BST_UNCHECKED);
        }
            return TRUE;

        case MODO_2D_POLAR:
        {
            DesactivarModos(hwndDlg);
            CheckDlgButton(hwndDlg, MODO_2D_POLAR, BST_CHECKED);
            modoActual = MODO_2D_POLAR;

            g2d.setModo(POLAR);
            g2d.setOpPolar(1);
            ResetCombo(hwndDlg, COMBO_POLAR_2D);

            es2D = true;

            g3d.setRotarAutomaticoFunc(false);
            g3d.setRotarAutomaticoPol(false);

            ResetCombo(hwndDlg, COMBO_FUNC_2D);
            ResetCombo(hwndDlg, COMBO_POLAR_3D);
            ResetCombo(hwndDlg, COMBO_FUNC_3D);

            CheckDlgButton(hwndDlg, OPCION_ROTAR_AUTO, BST_UNCHECKED);
        }
            return TRUE;

        case MODO_3D_FUNC:
        {
            DesactivarModos(hwndDlg);
            CheckDlgButton(hwndDlg, MODO_3D_FUNC, BST_CHECKED);
            modoActual = MODO_3D_FUNC;

            g3d.setModo(FUNC);
            g3d.setOpFun(1);
            ResetCombo(hwndDlg, COMBO_FUNC_3D);

            es2D = false;

            if (!g3d.getRotar_AutomaticoFunc())
                g3d.setAngulos(0.0f, 0.0f, 0.0f);

            if (g3d.getRotar_AutomaticoPol())
                g3d.setRotarAutomaticoPol(false);

            ResetCombo(hwndDlg, COMBO_FUNC_2D);
            ResetCombo(hwndDlg, COMBO_POLAR_3D);
            ResetCombo(hwndDlg, COMBO_POLAR_2D);

            CheckDlgButton(hwndDlg, OPCION_ROTAR_AUTO, BST_UNCHECKED);
        }
            return TRUE;

        case MODO_3D_POLAR:
        {
            DesactivarModos(hwndDlg);
            CheckDlgButton(hwndDlg, MODO_3D_POLAR, BST_CHECKED);
            modoActual = MODO_3D_POLAR;

            g3d.setModo(POLAR);
            g3d.setOpPolar(1);
            ResetCombo(hwndDlg, COMBO_POLAR_3D);

            es2D = false;

            if (!g3d.getRotar_AutomaticoPol())
                g3d.setAngulos(0.0f, 0.0f, 0.0f);

            if (g3d.getRotar_AutomaticoFunc())
                g3d.setRotarAutomaticoFunc(false);

            ResetCombo(hwndDlg, COMBO_FUNC_2D);
            ResetCombo(hwndDlg, COMBO_FUNC_3D);
            ResetCombo(hwndDlg, COMBO_POLAR_2D);

            CheckDlgButton(hwndDlg, OPCION_ROTAR_AUTO, BST_UNCHECKED);
        }
            return TRUE;

        case BOTON_AMPLITUD_SUBIR:
        {
            g2d.modificarA(aumentarL);
            SetDlgFloat(hwndDlg, EDITAR_AMPLITUD, g2d.getA());
        }
            return TRUE;

        case BOTON_AMPLITUD_BAJAR:
        {
            g2d.modificarA(-aumentarL);
            SetDlgFloat(hwndDlg, EDITAR_AMPLITUD, g2d.getA());
        }
            return TRUE;

        case BOTON_FRECUENCIA_SUBIR:
        {
            g2d.modificarB(aumentarL);
            SetDlgFloat(hwndDlg, EDITAR_FRECUENCIA, g2d.getB());
        }
            return TRUE;

        case BOTON_FRECUENCIA_BAJAR:
        {
            g2d.modificarB(-aumentarL);
            SetDlgFloat(hwndDlg, EDITAR_FRECUENCIA, g2d.getB());
        }
            return TRUE;

        case BOTON_DESFASE_SUBIR:
        {
            g2d.modificarC(aumentarL);
            SetDlgFloat(hwndDlg, EDITAR_DESFASE, g2d.getC());
        }
            return TRUE;

        case BOTON_DESFASE_BAJAR:
        {
            g2d.modificarC(-aumentarL);
            SetDlgFloat(hwndDlg, EDITAR_DESFASE, g2d.getC());
        }
            return TRUE;

        case BOTON_DESPLAZAMIENTO_SUBIR:
        {
            g2d.modificarD(aumentarL);
            SetDlgFloat(hwndDlg, EDITAR_DESPLAZAMIENTO, g2d.getD());
        }
            return TRUE;

        case BOTON_DESPLAZAMIENTO_BAJAR:
        {
            g2d.modificarD(-aumentarL);
            SetDlgFloat(hwndDlg, EDITAR_DESPLAZAMIENTO, g2d.getD());
        }
            return TRUE;

        case BOTON_RANGO_BAJAR:
        {
            g2d.modificarRango(-aumentarL);
            SetDlgFloat(hwndDlg, EDITAR_RANGO, g2d.getR());
        }
            return TRUE;

        case BOTON_RANGO_SUBIR:
        {
            g2d.modificarRango(aumentarL);
            SetDlgFloat(hwndDlg, EDITAR_RANGO, g2d.getR());
        }
            return TRUE;

        case OPCION_ROTAR_AUTO:
        {
            bool on = IsDlgButtonChecked(hwndDlg, OPCION_ROTAR_AUTO) == BST_CHECKED;

            if (!es2D)
            {
                if (g3d.retModo() == FUNC)
                {
                    g3d.setRotarAutomaticoFunc(on);
                    g3d.setRotarAutomaticoPol(false);
                }
                else if (g3d.retModo() == POLAR)
                {
                    g3d.setRotarAutomaticoPol(on);
                    g3d.setRotarAutomaticoFunc(false);
                }
            }
            else
            {
                CheckDlgButton(hwndDlg, OPCION_ROTAR_AUTO, BST_UNCHECKED);
            }
        }
            return TRUE;

        case BOTON_FUN3D_VAR_AUMENTAR:
        {
            g3d.setFun3dVar(g3d.getFun3dVar() + deltaVar3D);
            SetDlgFloat(hwndDlg, EDITAR_FUN3D_VAR, g3d.getFun3dVar());
        }
            return TRUE;

        case BOTON_FUN3D_VAR_DISMINUIR:
        {
            g3d.setFun3dVar(g3d.getFun3dVar() - deltaVar3D);
            SetDlgFloat(hwndDlg, EDITAR_FUN3D_VAR, g3d.getFun3dVar());
        }
            return TRUE;

        case BOTON_FUN3D_DIV_AUMENTAR:
        {
            g3d.setFun3dDivisor(g3d.getFun3dDivisor() + deltaDivF3D);
            SetDlgFloat(hwndDlg, EDITAR_FUN3D_DIV, g3d.getFun3dDivisor());
        }
            return TRUE;

        case BOTON_FUN3D_DIV_DISMINUIR:
        {
            g3d.setFun3dDivisor(g3d.getFun3dDivisor() - deltaDivF3D);
            SetDlgFloat(hwndDlg, EDITAR_FUN3D_DIV, g3d.getFun3dDivisor());
        }
            return TRUE;

        case BOTON_POL3D_VARTHETA_AUMENTAR:
        {
            g3d.setPol3dVarTheta(g3d.getPol3dVarTheta() + deltaPasoAngulo);
            SetDlgFloat(hwndDlg, EDITAR_POL3D_VARTHETA, g3d.getPol3dVarTheta());
        }
            return TRUE;

        case BOTON_POL3D_VARTHETA_DISMINUIR:
        {
            g3d.setPol3dVarTheta(g3d.getPol3dVarTheta() - deltaPasoAngulo);
            SetDlgFloat(hwndDlg, EDITAR_POL3D_VARTHETA, g3d.getPol3dVarTheta());
        }
            return TRUE;

        case BOTON_POL3D_VARPHI_AUMENTAR:
        {
            g3d.setPol3dVarPhi(g3d.getPol3dVarPhi() + deltaPasoAngulo);
            SetDlgFloat(hwndDlg, EDITAR_POL3D_VARPHI, g3d.getPol3dVarPhi());
        }
            return TRUE;

        case BOTON_POL3D_VARPHI_DISMINUIR:
        {
            g3d.setPol3dVarPhi(g3d.getPol3dVarPhi() - deltaPasoAngulo);
            SetDlgFloat(hwndDlg, EDITAR_POL3D_VARPHI, g3d.getPol3dVarPhi());
        }
            return TRUE;

        case BOTON_POL3D_MULTHETA_AUMENTAR:
        {
            g3d.setPol3dMultTheta(g3d.getPol3dMultTheta() + deltaMultAngulo);
            SetDlgFloat(hwndDlg, EDITAR_POL3D_MULTHETA, g3d.getPol3dMultTheta());
        }
            return TRUE;

        case BOTON_POL3D_MULTHETA_DISMINUIR:
        {
            g3d.setPol3dMultTheta(g3d.getPol3dMultTheta() - deltaMultAngulo);
            SetDlgFloat(hwndDlg, EDITAR_POL3D_MULTHETA, g3d.getPol3dMultTheta());
        }
            return TRUE;

        case BOTON_POL3D_MULTPHI_AUMENTAR:
        {
            g3d.setPol3dMultPhi(g3d.getPol3dMultPhi() + deltaMultAngulo);
            SetDlgFloat(hwndDlg, EDITAR_POL3D_MULTPHI, g3d.getPol3dMultPhi());
        }
            return TRUE;

        case BOTON_POL3D_MULTPHI_DISMINUIR:
        {
            g3d.setPol3dMultPhi(g3d.getPol3dMultPhi() - deltaMultAngulo);
            SetDlgFloat(hwndDlg, EDITAR_POL3D_MULTPHI, g3d.getPol3dMultPhi());
        }
            return TRUE;

        case BOTON_POL3D_VARPHI2_AUMENTAR:
        {
            g3d.setPol3dVarPhi2(g3d.getPol3dVarPhi2() + deltaPasoAngulo);
            SetDlgFloat(hwndDlg, EDITAR_POL3D_VARPHI2, g3d.getPol3dVarPhi2());
        }
            return TRUE;

        case BOTON_POL3D_VARPHI2_DISMINUIR:
        {
            g3d.setPol3dVarPhi2(g3d.getPol3dVarPhi2() - deltaPasoAngulo);
            SetDlgFloat(hwndDlg, EDITAR_POL3D_VARPHI2, g3d.getPol3dVarPhi2());
        }
            return TRUE;

        case BOTON_POL3D_MULTHETA2_AUMENTAR:
        {
            g3d.setPol3dMultTheta2(g3d.getPol3dMultTheta2() + deltaMultAngulo);
            SetDlgFloat(hwndDlg, EDITAR_POL3D_MULTHETA2, g3d.getPol3dMultTheta2());
        }
            return TRUE;

        case BOTON_POL3D_MULTHETA2_DISMINUIR:
        {
            g3d.setPol3dMultTheta2(g3d.getPol3dMultTheta2() - deltaMultAngulo);
            SetDlgFloat(hwndDlg, EDITAR_POL3D_MULTHETA2, g3d.getPol3dMultTheta2());
        }
            return TRUE;
        }
    }
        return TRUE;
    }
    return FALSE;
}

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    hInst = hInstance;
    InitCommonControls();
    return DialogBox(hInst, MAKEINTRESOURCE(DLG_MAIN), NULL, (DLGPROC)DlgMain);
}

#include "GUIMyFrame1.h"
#include <wx/dcclient.h>
#include <wx/dcmemory.h>
#include <wx/dcbuffer.h>
#include <cmath>
#include <algorithm>

GUIMyFrame1::GUIMyFrame1( wxWindow* parent )
:
MyFrame1( parent, wxID_ANY, wxT("Zadanie 8"), wxDefaultPosition, wxSize(530, 650), wxCAPTION | wxMINIMIZE_BOX | wxCLOSE_BOX | wxSYSTEM_MENU )
{
    // this->SetWindowStyle(wxCAPTION | wxMINIMIZE_BOX | wxCLOSE_BOX | wxSYSTEM_MENU);
    
    // // Opcjonalnie: ustawienie tytułu okna, jeśli nie jest ustawiony
    // this->SetTitle("Lab 8 - Voxel Space");

    m_panel1->Bind(wxEVT_PAINT, &GUIMyFrame1::OnPaint, this);
    
    // Załadowanie domyślnych danych
    rawData = PrepareData(1);
    CalculateShepard();
}

void GUIMyFrame1::m_button1_click( wxCommandEvent& event )
{
    // TODO: Implement m_button1_click
    rawData = PrepareData(1);
    CalculateShepard();
    Repaint();
}

void GUIMyFrame1::m_button2_click( wxCommandEvent& event )
{
// TODO: Implement m_button2_click
    rawData = PrepareData(2);
    CalculateShepard();
    Repaint();
}

void GUIMyFrame1::m_button3_click( wxCommandEvent& event )
{
// TODO: Implement m_button3_click
    rawData = PrepareData(3);
    CalculateShepard();
    Repaint();
}

void GUIMyFrame1::m_button4_click( wxCommandEvent& event )
{
// TODO: Implement m_button4_click
    rawData = PrepareData(4);
    CalculateShepard();
    Repaint();
}

void GUIMyFrame1::m_cb_color_click( wxCommandEvent& event )
{
// TODO: Implement m_cb_color_click
    Repaint();
}

void GUIMyFrame1::m_s_rotation_onscroll( wxScrollEvent& event )
{
m_st_rotation->SetLabel(wxString::Format("Obrot: %d stopni.",m_s_rotation->GetValue()));
CalculateShepard(); // Musimy przeliczyć siatkę po obrocie punktów
Repaint();
}

void GUIMyFrame1::m_s_tilt_onscroll( wxScrollEvent& event )
{
Repaint();
}

void GUIMyFrame1::CalculateShepard()
{
    // 1. Obracamy punkty o zadany kąt alfa
    float angle = m_s_rotation->GetValue() * M_PI / 180.0;
    std::vector<DataPoint> rotatedData = rawData;

    for (auto& p : rotatedData) {
        float x_new = p.x * cos(angle) - p.y * sin(angle);
        float y_new = p.x * sin(angle) + p.y * cos(angle);
        p.x = x_new;
        p.y = y_new;
    }

    // 2. Interpolujemy funkcję do regularnej siatki metodą Sheparda
    // Zakładamy zakres [-2.5, 2.5] dla siatki 100x100
    float step = 5.0f / 100.0f;
    minZ = 1e10;
    maxZ = -1e10;

    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            float x = -2.5f + i * step;
            float y = -2.5f + j * step;

            float num = 0.0f;
            float den = 0.0f;
            bool exact = false;

            for (const auto& p : rotatedData) {
                float distSq = (x - p.x) * (x - p.x) + (y - p.y) * (y - p.y);
                if (distSq < 0.0001f) {
                    grid[i][j] = p.z;
                    exact = true;
                    break;
                }
                float w = 1.0f / (distSq * distSq); // Waga 1/d^4 dla lepszego wygładzenia, klasycznie 1/d^2
                num += w * p.z;
                den += w;
            }

            if (!exact) {
                if (den != 0)
                    grid[i][j] = num / den;
                else
                    grid[i][j] = 0;
            }

            if (grid[i][j] < minZ) minZ = grid[i][j];
            if (grid[i][j] > maxZ) maxZ = grid[i][j];
        }
    }
}

void GUIMyFrame1::Repaint()
{
    m_panel1->Refresh();
    m_panel1->Update();
}

void GUIMyFrame1::OnPaint(wxPaintEvent& event)
{
    wxBufferedPaintDC dc(m_panel1);
    
    // Czyścimy tło
    dc.SetBackground(wxBrush(wxColour(255, 255, 255)));
    dc.Clear();

    int w, h;
    m_panel1->GetSize(&w, &h);
    
    // Tablica horyzontu (inicjalnie dolna krawędź ekranu)
    std::vector<int> horizon(w, h);

    // Parametry Voxel Space
    // Rysujemy od przodu (z=0) do tyłu (z=99) czy odwrotnie?
    // Przy algorytmie z horyzontem (floating horizon) rysujemy OD PRZODU DO TYŁU.
    // Dzięki temu wiemy, co jest zasłonięte.
    
    bool colorMode = m_cb_color->IsChecked();
    float tilt = m_s_tilt->GetValue() / 100.0f; // 0.0 - 1.0
    
    // Ustawienia kamery
    float fov = 300.0f; // "Zoom"
    float camHeight = (maxZ - minZ) * 1.5f + 5.0f; // Wysokość kamery nad terenem
    float camY = -3.0f; // Pozycja Y kamery (przed siatką)
    
    // Przesunięcie środka rysowania
    int centerX = w / 2;
    int centerY = h / 2 + (tilt - 0.5f) * h; 

    // Rysujemy "od bliska" (j=0, dół siatki) do "daleka" (j=99, góra siatki)
    for (int j = 0; j < 100; j++) {
        // Obliczamy pozycję Z w przestrzeni ekranu (głębię)
        // Siatka jest od -2.5 do 2.5. Przesuwamy, żeby była przed kamerą.
        float z = -2.5f + j * (5.0f/100.0f) - camY; 
        if (z < 0.1f) continue; // Zabezpieczenie przed dzieleniem przez 0

        float scale = fov / z;

        // Rozciągamy siatkę 100x100 na szerokość okna
        // Iterujemy po X na ekranie
        for (int x_screen = 0; x_screen < w; x_screen++) {
            
            // Mapowanie x_screen na współrzędną i w siatce (0..99)
            // Zakładamy, że siatka jest wycentrowana na ekranie
            float x_world = (x_screen - centerX) / scale;
            
            // Przeliczamy x_world na indeks i (zakres -2.5 do 2.5)
            float i_float = (x_world + 2.5f) / (5.0f / 100.0f);
            
            int i = (int)i_float;
            if (i < 0 || i >= 100) continue; // Poza siatką

            // Pobieramy wysokość
            float height = grid[i][j];
            
            // Rzutowanie na ekran Y
            // y_screen = (height - camHeight) * scale + centerY
            // Ale w grafice komputerowej Y rośnie w dół, a w 3D w górę.
            // Odwracamy znak height.
            int y_screen = centerY - (int)((height - minZ) * 30.0f * scale / 300.0f) + (tilt * 100);
            
            // Zabezpieczenie przed wyjściem poza ekran
            if (y_screen < 0) y_screen = 0;
            if (y_screen >= h) y_screen = h - 1;

            // Rysowanie (Floating Horizon)
            if (y_screen < horizon[x_screen]) {
                // Wybór koloru
                wxColor c;
                if (colorMode) {
                    float val = (height - minZ) / (maxZ - minZ);
                    // Prosta mapa kolorów: Niebieski -> Zielony -> Czerwony
                    unsigned char r = (unsigned char)(val * 255);
                    unsigned char b = (unsigned char)((1.0f - val) * 255);
                    c = wxColor(r, val > 0.5 ? 255 - r : r * 2, b);
                }
                else {
                    unsigned char gray = (unsigned char)(((height - minZ) / (maxZ - minZ)) * 255);
                    c = wxColor(gray, gray, gray);
                }

                dc.SetPen(wxPen(c));
                // Rysujemy pionową linię od poprzedniego horyzontu (lub w dół, w zależności od implementacji)
                // W metodzie voxel space rysuje się linię pionową od y_screen do horizon[x]
                dc.DrawLine(x_screen, y_screen, x_screen, horizon[x_screen]);
                
                // Aktualizacja horyzontu
                horizon[x_screen] = y_screen;
            }
        }
    }   
}

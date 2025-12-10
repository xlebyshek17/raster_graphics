#include "GUIMyFrame1.h"
#include "iostream"

GUIMyFrame1::GUIMyFrame1( wxWindow* parent )
:
MyFrame1( parent )
{
 m_staticText1->SetLabel(_(L"Jasno\u015B\u0107"));
 m_b_threshold->SetLabel(_(L"Pr\u00F3g 128"));
 this->SetBackgroundColour(wxColor(192, 192, 192));
 m_scrolledWindow->SetScrollbars(25, 25, 52, 40);
 m_scrolledWindow->SetBackgroundColour(wxColor(192, 192, 192));
}

void GUIMyFrame1::m_scrolledWindow_update( wxUpdateUIEvent& event )
{
 Repaint();
}

void GUIMyFrame1::m_b_grayscale_click( wxCommandEvent& event )
{
    Img_Cpy = Img_Org.ConvertToGreyscale();
    Repaint();
}

void GUIMyFrame1::m_b_blur_click( wxCommandEvent& event )
{
    Img_Cpy = Img_Org.Blur(5);
    Repaint();
}

void GUIMyFrame1::m_b_mirror_click( wxCommandEvent& event )
{
    Img_Cpy = Img_Org.Mirror(true);
    Repaint();
}

void GUIMyFrame1::m_b_replace_click( wxCommandEvent& event )
{
    Img_Cpy = Img_Org.Copy();
    Img_Cpy.Replace(254, 0, 0, 0, 0, 255); // reapint modyfikuje sam obrazek
    Repaint();
}

void GUIMyFrame1::m_b_rescale_click( wxCommandEvent& event )
{
    Img_Cpy = Img_Org.Scale(320, 240);
    Repaint();
}

void GUIMyFrame1::m_b_rotate_click( wxCommandEvent& event )
{
    double angle = 30 * M_PI / 180.0;
    Img_Cpy = Img_Org.Rotate(angle, wxPoint(Img_Org.GetWidth() / 2, Img_Org.GetHeight() / 2));
    Repaint();
}

void GUIMyFrame1::m_b_rotate_hue_click( wxCommandEvent& event )
{
    Img_Cpy = Img_Org.Copy();
    Img_Cpy.RotateHue(0.5);
    Repaint();
}

void GUIMyFrame1::m_b_mask_click( wxCommandEvent& event )
{
    Img_Cpy = Img_Org.Copy();
    Img_Cpy.SetMaskFromImage(Img_Mask, 0, 0, 0);
    Repaint();
}

void GUIMyFrame1::m_s_brightness_scroll( wxScrollEvent& event )
{
// Tutaj, w reakcji na zmiane polozenia suwaka, wywolywana jest funkcja
// Brightness(...), ktora zmienia jasnosc. W tym miejscu nic nie
// zmieniamy. Do uzupelnienia pozostaje funkcja Brightness(...)
    Brightness(m_s_brightness->GetValue() - 100);
    Repaint();
}

void GUIMyFrame1::m_s_contrast_scroll( wxScrollEvent& event )
{
// Tutaj, w reakcji na zmiane polozenia suwaka, wywolywana jest funkcja
// Contrast(...), ktora zmienia kontrast. W tym miejscu nic nie
// zmieniamy. Do uzupelnienia pozostaje funkcja Contrast(...)
Contrast(m_s_contrast->GetValue() - 100);
Repaint();
}

void GUIMyFrame1::m_b_prewitt_click( wxCommandEvent& event )
{
    // TO DO: Pionowa maska Prewitta
    Img_Cpy = Img_Org.Copy();
    
    unsigned char* src = Img_Cpy.GetData();
    unsigned char* dst = Img_Cpy.GetData();
    int w = Img_Org.GetWidth();
    int h = Img_Org.GetHeight();

    // Maska Prewitta:
    // -1  0  1
    // -1  0  1
    // -1  0  1

    for (int y = 1; y < h - 1; ++y) {
        for (int x = 1; x < w - 1; ++x) {
            for (int c = 0; c < 3; ++c) { // Dla każdego kanału RGB
                int val = 0;
                // Kolumna lewa (-1)
                val += -1 * src[3 * ((y - 1) * w + (x - 1)) + c];
                val += -1 * src[3 * (y * w + (x - 1)) + c];
                val += -1 * src[3 * ((y + 1) * w + (x - 1)) + c];

                // Kolumna prawa (+1)
                val += 1 * src[3 * ((y - 1) * w + (x + 1)) + c];
                val += 1 * src[3 * (y * w + (x + 1)) + c];
                val += 1 * src[3 * ((y + 1) * w + (x + 1)) + c];

                // Kolumna środkowa (0) - pomijamy, bo mnożymy przez 0

                // Normalizacja wyników
                if (val < 0) val = 0;
                if (val > 255) val = 255; 

                dst[3 * (y * w + x) + c] = static_cast<unsigned char>(val);
            }
        }
    }
    Repaint();
}

void GUIMyFrame1::m_b_threshold_click( wxCommandEvent& event )
{
 // TO DO: Prog o wartosci 128 dla kazdego kanalu niezaleznie
    Img_Cpy = Img_Org.Copy();
    unsigned char* data = Img_Cpy.GetData();
    long size = Img_Cpy.GetWidth() * Img_Cpy.GetHeight() * 3;

    for (long i = 0; i < size; ++i) {
        if (data[i] > 128) data[i] = 255;
        else data[i] = 0;
    }
    Repaint();
}


void GUIMyFrame1::Contrast(int value)
{
    // TO DO: Zmiana kontrastu obrazu. value moze przyjmowac wartosci od -100 do 100
    // Inew = (Iold - 128.0) * contrast + 128.0
    Img_Cpy = Img_Org.Copy();
    unsigned char* data = Img_Cpy.GetData(); 

    long size = Img_Cpy.GetWidth() * Img_Cpy.GetHeight() * 3;
    double contrast = (100.0 + value) / 100.0;

    for (int i = 0; i < size; i++) {
        int new_val = (data[i] - 128.0) * contrast + 128.0;

        if (new_val < 0) new_val = 0;
        if (new_val > 255) new_val = 255;

        data[i] = static_cast<unsigned char>(new_val);
    }

}

void GUIMyFrame1::Repaint()
{
 wxBitmap bitmap(Img_Cpy);          // Tworzymy tymczasowa bitmape na podstawie Img_Cpy
 wxClientDC dc(m_scrolledWindow);   // Pobieramy kontekst okna
 m_scrolledWindow->DoPrepareDC(dc); // Musimy wywolac w przypadku wxScrolledWindow, zeby suwaki prawidlowo dzialaly
 
 dc.Clear();
 
 dc.DrawBitmap(bitmap, 0, 0, true); // Rysujemy bitmape na kontekscie urzadzenia
}

void GUIMyFrame1::Brightness(int value)
{
    // Inew = Iold + brightness

    Img_Cpy = Img_Org.Copy();
    unsigned char* data = Img_Cpy.GetData();

    long size = Img_Cpy.GetWidth() * Img_Cpy.GetHeight() * 3;

    for (int i = 0; i < size; i++) {
        int new_val = data[i] + value;

        if (new_val < 0) new_val = 0;
        if (new_val > 255) new_val = 255;

        data[i] = static_cast<unsigned char>(new_val);
    }
}
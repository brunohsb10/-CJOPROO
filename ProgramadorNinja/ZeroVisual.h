//----------------------------------------------------------------------
// Programador Ninja - ZeroVisual.h
// Comentarios didaticos: explicacao da implementacao original.
//----------------------------------------------------------------------
#pragma once
#include "raylib.h"
#include <cmath>

// Desenho compartilhado do zero barrado e das metades.
// A barra toca o centro da espessura do contorno, sem ultrapassar a borda.
// Agrupa funcoes e constantes de desenho sem criar uma classe.
namespace ZeroVisual {
    const float RX = 21.0f;     // raio horizontal da elipse
    const float RY = 26.0f;     // raio vertical da elipse
    // Espessura dos segmentos que formam o simbolo.
    const float ESPESSURA = 6.0f;
    // Constante pi para os calculos trigonometricos.
    const float PI_F = 3.14159265358979323846f;

    // Rotaciona um ponto local ao redor da origem.
    inline Vector2 Girar(Vector2 p, float graus) {
        // Converte graus para radianos, unidade usada por seno e cosseno.
        float a = graus * PI_F / 180.0f;
        return {p.x * cosf(a) - p.y * sinf(a),
                p.x * sinf(a) + p.y * cosf(a)};
    }

    // Rotaciona o ponto local e soma a posicao central na tela.
    inline Vector2 Transladar(Vector2 centro, Vector2 p, float graus) {
        Vector2 q = Girar(p, graus);
        return {centro.x + q.x, centro.y + q.y};
    }

    // Desenha o contorno eliptico e a barra diagonal.
    inline void DesenharZero(Vector2 centro, Color cor) {
        // Aproxima a elipse com 48 segmentos de reta.
        const int segmentos = 48;
        for (int i = 0; i < segmentos; ++i) {
            // Calcula os angulos dos extremos do segmento.
            float a = 2.0f * PI_F * i / segmentos;
            float b = 2.0f * PI_F * (i + 1) / segmentos;
            // Converte os angulos em coordenadas da elipse.
            Vector2 p1 = {centro.x + RX * cosf(a), centro.y + RY * sinf(a)};
            Vector2 p2 = {centro.x + RX * cosf(b), centro.y + RY * sinf(b)};
            DrawLineEx(p1, p2, ESPESSURA, cor);
        }
        // Intersecao exata com a elipse: (x/RX)^2 + (y/RY)^2 = 1.
        // Com t = sqrt(1/2), as pontas encostam no contorno.
        const float t = 0.70710678118f;
        Vector2 inicio = {centro.x - RX * t, centro.y + RY * t};
        Vector2 fim = {centro.x + RX * t, centro.y - RY * t};
        // Desenha a barra entre os dois pontos calculados.
        DrawLineEx(inicio, fim, ESPESSURA, cor);
    }

    // O corte coincide exatamente com a barra diagonal (/).
    // Os extremos da barra estao nos angulos 135 e 315 graus da elipse.
    // Cada fragmento e um arco de 180 graus + a propria diagonal.
    // Desenha um dos dois arcos do zero, com rotacao independente.
    inline void DesenharMetade(Vector2 centro, bool esquerda,
                               float rotacao, Color cor) {
        // Divide o arco de 180 graus em 36 segmentos.
        const int segmentos = 36;
        // Escolhe o angulo inicial conforme a metade.
        const float inicio = esquerda ? 3.0f * PI_F / 4.0f
                                     : 7.0f * PI_F / 4.0f;
        for (int i = 0; i < segmentos; ++i) {
            // Percorre metade da elipse a partir do angulo escolhido.
            float a = inicio + PI_F * i / segmentos;
            float b = inicio + PI_F * (i + 1) / segmentos;
            Vector2 p1 = {RX * cosf(a), RY * sinf(a)};
            Vector2 p2 = {RX * cosf(b), RY * sinf(b)};
            // Transforma os pontos locais antes de desenhar o segmento.
            DrawLineEx(Transladar(centro, p1, rotacao),
                       Transladar(centro, p2, rotacao), ESPESSURA, cor);
        }
        // A barra inteira e a borda compartilhada entre as duas partes.
        // Desenhada em cada fragmento, ela se separa junto com eles.
        const float t = 0.70710678118f;
        Vector2 inferior = {-RX * t, RY * t};
        Vector2 superior = { RX * t,-RY * t};
        // Desenha a diagonal completa como borda de cada fragmento; ela e duplicada visualmente.
        DrawLineEx(Transladar(centro, inferior, rotacao),
                   Transladar(centro, superior, rotacao), ESPESSURA, cor);
    }
}

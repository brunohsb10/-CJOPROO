//----------------------------------------------------------------------
// Programador Ninja - Numero.cpp
// Comentarios didaticos: explicacao da implementacao original.
//----------------------------------------------------------------------
#include "Numero.h"
#include "ZeroVisual.h"
#include <algorithm>

// Inicializa um objeto abaixo da tela com velocidade aleatoria.
Numero::Numero(TipoNumero tipo) {
    type = tipo;
    // Define o raio de colisao.
    radius = 31.0f;
    // Sorteia a coordenada horizontal e inicia abaixo da janela.
    position = {(float)GetRandomValue(70, GetScreenWidth()-70),
                (float)GetScreenHeight()+radius};
    // Sorteia a velocidade horizontal e o impulso vertical negativo (subida).
    velocity = {(float)GetRandomValue(-130, 130),
                (float)GetRandomValue(-820, -700)};
    active = true;
}

// Destrutor vazio: nao ha texturas ou outros recursos manuais.
Numero::~Numero() {}

// Atualiza o movimento usando o tempo entre quadros.
void Numero::Update(float deltaTime) {
    // Aplica a gravidade: o eixo Y cresce para baixo.
    velocity.y += 700.0f * deltaTime;
    // Integra a velocidade para obter a nova posicao.
    position.x += velocity.x * deltaTime;
    position.y += velocity.y * deltaTime;
    // Rebate o objeto nas laterais invertendo a velocidade horizontal.
    if (position.x < radius) { position.x = radius; velocity.x = -velocity.x; }
    if (position.x > GetScreenWidth()-radius) {
        position.x = GetScreenWidth()-radius;
        velocity.x = -velocity.x;
    }
}

// Escolhe verde para zero, vermelho para O e cinza para bomba.
Color Numero::GetColor() const {
    if (type == ZERO) return GREEN;
    if (type == LETRA_O) return RED;
    return DARKGRAY;
}

// Desenha apenas objetos ativos.
void Numero::Draw() const {
    if (!active) return;
    if (type == ZERO) {
        // Usa o desenho geometrico compartilhado do zero barrado.
        ZeroVisual::DesenharZero(position, GREEN);
        return;
    }
    // Desenha a letra O como um anel vermelho, sem usar fonte.
    if (type == LETRA_O) {
        // O raio externo corresponde ao raio de colisao.
        // A diferenca entre os raios define a espessura do anel.
        DrawRing(position, radius - 8.0f, radius,
                 0.0f, 360.0f, 100, RED);
        return;
    }

    // Mantem o desenho original da bomba.
    DrawCircleV(position, radius, GetColor());
    const char* texto = "!";
    int tamanho = 43;
    // Mede o texto para centraliza-lo horizontalmente.
    int largura = MeasureText(texto, tamanho);
    DrawText(texto, (int)(position.x-largura/2),
             (int)(position.y-tamanho/2), tamanho, WHITE);
}

// Calcula a menor distancia do centro ao segmento percorrido pelo mouse.
bool Numero::FoiCortado(Vector2 inicio, Vector2 fim) const {
    // Calcula o vetor de deslocamento do mouse.
    float dx = fim.x - inicio.x;
    float dy = fim.y - inicio.y;
    // Calcula o comprimento ao quadrado, evitando raiz quadrada.
    float comprimento2 = dx*dx + dy*dy;
    // Ignora segmentos praticamente sem movimento.
    if (comprimento2 < 0.0001f) return false;
    // Projeta o centro do objeto sobre a reta do movimento.
    float t = ((position.x-inicio.x)*dx + (position.y-inicio.y)*dy)/comprimento2;
    // Limita a projecao ao segmento, entre inicio (0) e fim (1).
    t = std::max(0.0f, std::min(1.0f, t));
    // Calcula o ponto mais proximo no segmento.
    float px = inicio.x + t*dx;
    float py = inicio.y + t*dy;
    // Calcula a diferenca entre o centro e esse ponto.
    float distanciaX = position.x-px;
    float distanciaY = position.y-py;
    // Ha corte quando a distancia ao quadrado nao supera o raio ao quadrado.
    return distanciaX*distanciaX + distanciaY*distanciaY <= radius*radius;
}

// Testa se ate a borda superior do objeto esta abaixo da janela.
bool Numero::SaiuDaTela() const {
    // So considera perdido depois de cair abaixo da tela.
    return position.y-radius > GetScreenHeight();
}
// Consulta o estado ativo.
bool Numero::IsActive() const { return active; }
// Desativa o objeto para posterior remocao.
void Numero::Deactivate() { active = false; }
// Retorna o tipo do objeto.
TipoNumero Numero::GetType() const { return type; }
// Retorna a posicao do objeto.
Vector2 Numero::GetPosition() const { return position; }

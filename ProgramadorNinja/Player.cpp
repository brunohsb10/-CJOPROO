//----------------------------------------------------------------------
// Programador Ninja - Player.cpp
// Comentarios didaticos: explicacao da implementacao original.
//----------------------------------------------------------------------
#include "Player.h"

// Construtor: inicia as duas posicoes iguais e desativa o corte.
Player::Player() {
    // Consulta a posicao do cursor na Raylib.
    position = GetMousePosition();
    // Guarda a posicao anterior para formar o segmento de corte.
    previousPosition = position;
    cutting = false;
}

// Destrutor vazio: nao existem recursos manuais para liberar.
Player::~Player() {}

// Atualiza a espada a cada quadro.
void Player::Update(float deltaTime) {
    (void)deltaTime; // O mouse nao precisa de deltaTime.
    // Guarda a posicao anterior para formar o segmento de corte.
    previousPosition = position;
    // Consulta a posicao do cursor na Raylib.
    position = GetMousePosition();
    // Ajusta a posicao para permanecer na janela.
    CheckScreenLimits();
    // Nao cortar no primeiro quadro do clique.
    cutting = IsMouseButtonDown(MOUSE_BUTTON_LEFT) &&
              !IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Renderiza a linha azul durante o corte e a ponta branca.
void Player::Draw() const {
    if (cutting) DrawLineEx(previousPosition, position, 6.0f, SKYBLUE);
    DrawCircleV(position, 5.0f, WHITE);
}

// Corrige as coordenadas que ultrapassam os quatro limites.
void Player::CheckScreenLimits() {
    if (position.x < 0) position.x = 0;
    if (position.x > GetScreenWidth()) position.x = (float)GetScreenWidth();
    if (position.y < 0) position.y = 0;
    if (position.y > GetScreenHeight()) position.y = (float)GetScreenHeight();
}

// Getter da posicao atual.
Vector2 Player::GetPosition() const { return position; }
// Getter da posicao anterior.
Vector2 Player::GetPreviousPosition() const { return previousPosition; }
// Getter do estado de corte.
bool Player::IsCutting() const { return cutting; }

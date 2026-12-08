//----------------------------------------------------------------------
// Programador Ninja - Player.h
// Comentarios didaticos: explicacao da implementacao original.
//----------------------------------------------------------------------
#pragma once
#include "raylib.h"

class Player {
private:
    // Posicao atual do mouse.
    Vector2 position;
    // Posicao do mouse no quadro anterior.
    Vector2 previousPosition;
    // Indica se o botao esta mantido pressionado apos o primeiro quadro.
    bool cutting;
public:
    // Construtor: inicializa a espada.
    Player();
    // Destrutor da classe.
    ~Player();
    // Atualiza o controle do mouse.
    void Update(float deltaTime);
    // Desenha a espada sem modificar os atributos.
    void Draw() const;
    // Limita a posicao aos limites da janela.
    void CheckScreenLimits();
    // Retorna a posicao atual.
    Vector2 GetPosition() const;
    // Retorna a posicao anterior.
    Vector2 GetPreviousPosition() const;
    // Informa se o corte esta habilitado.
    bool IsCutting() const;
};

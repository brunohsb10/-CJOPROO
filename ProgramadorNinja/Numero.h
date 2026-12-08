//----------------------------------------------------------------------
// Programador Ninja - Numero.h
// Comentarios didaticos: explicacao da implementacao original.
//----------------------------------------------------------------------
#pragma once
#include "raylib.h"

// Tipos possiveis: alvo, obstaculo e bomba.
enum TipoNumero { ZERO, LETRA_O, BOMBA };

class Numero {
private:
    // Centro do objeto na tela.
    Vector2 position;
    // Velocidade horizontal e vertical em pixels por segundo.
    Vector2 velocity;
    // Raio usado na colisao circular.
    float radius;
    // Tipo do objeto.
    TipoNumero type;
    // Indica se o objeto ainda participa da partida.
    bool active;
public:
    // Construtor que recebe o tipo e impede conversao implicita.
    explicit Numero(TipoNumero tipo);
    // Destrutor.
    ~Numero();
    // Atualiza a fisica.
    void Update(float deltaTime);
    // Renderiza o objeto.
    void Draw() const;
    // Testa a intersecao entre o segmento do mouse e o circulo.
    bool FoiCortado(Vector2 inicio, Vector2 fim) const;
    // Verifica se o objeto caiu abaixo da janela.
    bool SaiuDaTela() const;
    // Consulta se o objeto esta ativo.
    bool IsActive() const;
    // Marca o objeto para remocao.
    void Deactivate();
    // Retorna o tipo.
    TipoNumero GetType() const;
    // Retorna o centro.
    Vector2 GetPosition() const;
    // Retorna a cor correspondente ao tipo.
    Color GetColor() const;
};

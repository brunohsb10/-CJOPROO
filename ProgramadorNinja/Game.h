//----------------------------------------------------------------------
// Programador Ninja - Game.h
// Comentarios didaticos: explicacao da implementacao original.
//----------------------------------------------------------------------
#pragma once
#include "Player.h"
#include "Numero.h"
#include <vector>

// Estados que controlam a tela e a logica da partida.
enum EstadoJogo { MENU, JOGANDO, GAME_OVER };

// Dados de um fragmento visual temporario.
struct Particula {
    // Posicao do elemento.
    Vector2 position;
    // Velocidade do elemento.
    Vector2 velocity;
    // Tempo de vida restante em segundos.
    float life;
    // Cor da particula.
    Color color;
};

// Cada metade do zero possui movimento independente.
struct MetadeZero {
    // Posicao do elemento.
    Vector2 position;
    // Velocidade do elemento.
    Vector2 velocity;
    // Raio usado para verificar a saida da metade da tela.
    float radius;
    // Angulo atual em graus.
    float rotation;
    // Velocidade de rotacao em graus por segundo.
    float angularSpeed;
    // Tempo de vida restante em segundos.
    float life;
    // Identifica qual arco do zero sera desenhado.
    bool esquerda;
};

class Game {
private:
    // Objeto que controla a espada.
    Player player;
    // Efeito sonoro reproduzido ao cortar uma bomba.
    Sound explosionSound;
    // Indica se o efeito foi carregado com sucesso.
    bool explosionLoaded;
    // Lista dinamica dos alvos e obstaculos.
    std::vector<Numero> numeros;
    // Lista dos efeitos de particulas.
    std::vector<Particula> particulas;
    // Lista das metades geradas pelos cortes.
    std::vector<MetadeZero> metades;
    // Estado atual da partida.
    EstadoJogo estado;
    // Pontuacao acumulada.
    int pontos;
    // Quantidade de vidas restantes.
    int vidas;
    // Quantidade de zeros consecutivos cortados sem erro.
    int combo;
    // Tempo acumulado desde a ultima criacao.
    float tempoSpawn;
    // Intervalo entre criacoes de objetos.
    float intervaloSpawn;
    // Sorteia e adiciona um objeto.
    void CriarNumero();
    // Cria fragmentos visuais.
    void CriarParticulas(Vector2 position, Color color);
    // Cria as duas partes do zero.
    void CriarMetades(Vector2 position);
    // Reinicia os dados da partida.
    void Iniciar();
public:
    // Construtor.
    Game();
    // Destrutor.
    ~Game();
    // Atualiza a logica da partida.
    void Update(float deltaTime);
    // Renderiza a tela atual.
    void Draw() const;
};

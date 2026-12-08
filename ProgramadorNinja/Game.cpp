//----------------------------------------------------------------------
// Programador Ninja - Game.cpp
// Comentarios didaticos: explicacao da implementacao original.
//----------------------------------------------------------------------
#include "Game.h"
#include "ZeroVisual.h"
#include <algorithm>
#include <cmath>

// Lista de inicializacao: comeca no menu, com tres vidas e sem pontos.
Game::Game() : estado(MENU), pontos(0), vidas(3), combo(0),
               tempoSpawn(0.0f), intervaloSpawn(1.0f) {
    // Inicializa o som e carrega o arquivo apenas se o audio estiver disponivel.
    explosionSound = {};
    explosionLoaded = false;
    if (IsAudioDeviceReady() && FileExists("assets/sounds/explosion.wav")) {
        explosionSound = LoadSound("assets/sounds/explosion.wav");
        explosionLoaded = explosionSound.frameCount > 0;
        if (explosionLoaded) {
			
			// Define o volume da explosao em 65%.
			SetSoundVolume(explosionSound, 0.65f);
			
			// Diminui a velocidade e aumenta a duracao do som.
			SetSoundPitch(explosionSound, 0.5f);
		}
    }
}
// Libera o som antes de fechar o dispositivo de audio.
Game::~Game() {
    if (explosionLoaded) UnloadSound(explosionSound);
}

// Limpa os objetos e restaura os valores iniciais para uma nova partida.
void Game::Iniciar() {
    // Interrompe uma explosao anterior ao reiniciar a partida.
    if (explosionLoaded) StopSound(explosionSound);
    numeros.clear();
    particulas.clear();
    metades.clear();
    pontos = 0;
    vidas = 3;
    combo = 0;
    tempoSpawn = 0.0f;
    intervaloSpawn = 1.0f;
    // Muda para a tela de jogo.
    estado = JOGANDO;
}

// Sorteia 70% de zeros, 20% de letras O e 10% de bombas.
void Game::CriarNumero() {
    int sorteio = GetRandomValue(1, 100);
    TipoNumero tipo = sorteio <= 70 ? ZERO : (sorteio <= 90 ? LETRA_O : BOMBA);
    // Constroi o objeto diretamente no vetor.
    numeros.emplace_back(tipo);
}

// Gera doze particulas com velocidades aleatorias e duracao de meio segundo.
void Game::CriarParticulas(Vector2 position, Color color) {
    for (int i = 0; i < 12; i++) {
        Particula p;
        p.position = position;
        p.velocity = {(float)GetRandomValue(-220, 220),
                      (float)GetRandomValue(-220, 220)};
        p.life = 0.5f;
        p.color = color;
        // Adiciona a particula ao vetor de efeitos.
        particulas.push_back(p);
    }
}

// Divide o zero pela diagonal da barra (/), nao pela vertical.
// Cria dois fragmentos independentes no centro do zero cortado.
void Game::CriarMetades(Vector2 position) {
    for (int i = 0; i < 2; i++) {
        MetadeZero m;
        // Identifica o primeiro fragmento como esquerdo.
        m.esquerda = (i == 0);
        m.position = position;
        // Afastamento perpendicular a barra: uma parte vai para
        // cima/esquerda e a outra para baixo/direita.
        // Define velocidades horizontais opostas e impulsos verticais diferentes.
        m.velocity = {m.esquerda ? -135.0f : 135.0f,
                      m.esquerda ? -225.0f : -65.0f};
        m.radius = 31.0f;
        m.rotation = 0.0f;
        // Faz as metades girarem em sentidos opostos.
        m.angularSpeed = m.esquerda ? -170.0f : 170.0f;
        // Limita a duracao do efeito a 1,8 segundo.
        m.life = 1.8f;
        metades.push_back(m);
    }
}

// Executa a logica de um quadro.
void Game::Update(float deltaTime) {
    // Atualiza o movimento da espada.
    player.Update(deltaTime);

    // No menu ou Game Over, aguarda ENTER e nao executa a fisica da partida.
    if (estado != JOGANDO) {
        if (IsKeyPressed(KEY_ENTER)) Iniciar();
        return;
    }

    // Acumula o tempo para criar o proximo objeto.
    tempoSpawn += deltaTime;
    if (tempoSpawn >= intervaloSpawn) {
        tempoSpawn = 0.0f;
        CriarNumero();
        // Reduz o intervalo conforme a pontuacao, com minimo de 0,4 segundo.
        intervaloSpawn = std::max(0.4f, 1.0f-pontos*0.0015f);
    }

    // Percorre os objetos por referencia para alterar os originais.
    for (Numero& numero : numeros) {
        // Ignora objetos ja desativados.
        if (!numero.IsActive()) continue;
        numero.Update(deltaTime);

        // Remove objetos que cairam; somente perder um zero custa vida.
        if (numero.SaiuDaTela()) {
            if (numero.GetType() == ZERO) {
                vidas--;
                combo = 0;
            }
            // Desativa o objeto atingido e gera particulas.
            numero.Deactivate();
            continue;
        }

        // Testa o segmento do mouse contra a area circular do objeto.
        if (player.IsCutting() && numero.FoiCortado(
                player.GetPreviousPosition(), player.GetPosition())) {
            // Desativa o objeto atingido e gera particulas.
            numero.Deactivate();
            CriarParticulas(numero.GetPosition(), numero.GetColor());
            if (numero.GetType() == ZERO) {
                // Cria as metades do zero e concede dez pontos.
                CriarMetades(numero.GetPosition());
                pontos += 10;
                combo++;
                // Concede dez pontos extras a cada tres zeros consecutivos.
                if (combo % 3 == 0) pontos += 10;
            // Cortar a letra O custa uma vida e zera o combo.
            } else if (numero.GetType() == LETRA_O) {
                vidas--;
                combo = 0;
            } else {
                // Reproduz a explosao uma unica vez ao atingir a bomba.
                if (explosionLoaded) PlaySound(explosionSound);
                // Cortar a bomba encerra a partida imediatamente.
                estado = GAME_OVER;
                break;
            }
        }
    }

    // Remove do vetor os objetos marcados como inativos.
    numeros.erase(std::remove_if(numeros.begin(), numeros.end(),
        [](const Numero& numero) { return !numero.IsActive(); }), numeros.end());

    // Impede vidas negativas e encerra a partida quando acabam.
    if (vidas <= 0) {
        vidas = 0;
        estado = GAME_OVER;
    }

    // Fisica das metades: afastamento, rotacao e gravidade.
    for (MetadeZero& m : metades) {
        // Aplica gravidade ao fragmento.
        m.velocity.y += 700.0f * deltaTime;
        // Atualiza a posicao com a velocidade de cada metade.
        m.position.x += m.velocity.x * deltaTime;
        m.position.y += m.velocity.y * deltaTime;
        // Atualiza o angulo e reduz o tempo de vida.
        m.rotation += m.angularSpeed * deltaTime;
        // Limita a duracao do efeito a 1,8 segundo.
        m.life -= deltaTime;
    }
    // Remove fragmentos expirados ou que cairam abaixo da janela.
    metades.erase(std::remove_if(metades.begin(), metades.end(),
        [](const MetadeZero& m) {
            return m.life <= 0.0f || m.position.y - m.radius > GetScreenHeight();
        }), metades.end());

    // Atualiza movimento, gravidade e duracao das particulas.
    for (Particula& p : particulas) {
        p.position.x += p.velocity.x * deltaTime;
        p.position.y += p.velocity.y * deltaTime;
        p.velocity.y += 300.0f * deltaTime;
        p.life -= deltaTime;
    }
    // Remove particulas cujo tempo de vida terminou.
    particulas.erase(std::remove_if(particulas.begin(), particulas.end(),
        [](const Particula& p) { return p.life <= 0.0f; }), particulas.end());
}

// Desenha as metades com o mesmo contorno e barra do zero original.
// Funcao auxiliar local que usa a geometria compartilhada do zero.
static void DesenharMetade(const MetadeZero& m) {
    ZeroVisual::DesenharMetade(m.position, m.esquerda, m.rotation, GREEN);
}

// Desenha a interface conforme o estado atual.
void Game::Draw() const {
    // Exibe titulo e instrucoes no menu.
    if (estado == MENU) {
        DrawText("PROGRAMADOR NINJA", 135, 160, 46, SKYBLUE);
        DrawText("Corte o 0 verde e evite a letra O vermelha!", 145, 270, 22, WHITE);
        DrawText("Nao corte as bombas!", 260, 310, 22, ORANGE);
        DrawText("ENTER para jogar", 275, 400, 28, YELLOW);
        return;
    }

    // Desenha objetos, fragmentos, particulas, placar e espada.
    if (estado == JOGANDO) {
        for (const Numero& numero : numeros) numero.Draw();
        for (const MetadeZero& m : metades) DesenharMetade(m);
        for (const Particula& p : particulas)
            DrawCircleV(p.position, 4.0f, p.color);
        DrawText(TextFormat("Pontos: %d", pontos), 15, 15, 25, WHITE);
        DrawText(TextFormat("Vidas: %d", vidas), 15, 48, 25, RED);
        DrawText(TextFormat("Combo: %d", combo), 15, 81, 22, YELLOW);
        player.Draw();
    // Exibe a pontuacao final e a instrucao para reiniciar.
    } else if (estado == GAME_OVER) {
        DrawText("GAME OVER", 230, 185, 54, RED);
        DrawText(TextFormat("Pontuacao: %d", pontos), 285, 285, 30, WHITE);
        DrawText("ENTER para reiniciar", 255, 385, 26, YELLOW);
    }
}

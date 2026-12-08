
//----------------------------------------------------------------------
//----------------------Programador Ninja-------------------------------
//----------------------------------------------------------------------

#include "raylib.h"
#include "Game.h"

//----------------------------------------------------------------------
//----------------------Funcao principal--------------------------------
//----------------------------------------------------------------------

int main(void) {
	
	// Cria a janela de 800 por 600 pixels.
	InitWindow(800, 600, "Programador Ninja");
	
	// Inicializa o dispositivo de audio.
	InitAudioDevice();
	
	// Define a taxa de quadros desejada.
	SetTargetFPS(60);
	
	// Usa a pasta do executavel se o som nao estiver
	// no diretorio atual.
	if (!FileExists("assets/sounds/explosion.wav")) {
		ChangeDirectory(GetApplicationDirectory());
	}
	
	//------------------------------------------------------------------
	// MUSICA DE FUNDO
	//------------------------------------------------------------------
	
	// Declara a variavel que armazena a musica.
	Music bgMusic = {};
	
	// Indica se a musica foi carregada corretamente.
	bool musicLoaded = false;
	
	// Verifica se o dispositivo de audio e o arquivo existem.
	if (IsAudioDeviceReady() &&
		FileExists("assets/music/programador_ninja_music.wav")) {
		
		// Carrega a musica de fundo.
		bgMusic = LoadMusicStream(
								  "assets/music/programador_ninja_music.wav"
								  );
		
		// Verifica se a musica foi carregada.
		musicLoaded = bgMusic.frameCount > 0;
		
		if (musicLoaded) {
			
			// Configura a musica para repetir continuamente.
			bgMusic.looping = true;
			
			// Define o volume da musica em 25%.
			SetMusicVolume(bgMusic, 0.10f);
			
			// Inicia a reproducao da musica.
			PlayMusicStream(bgMusic);
		}
	}
	else {
		
		// Exibe um aviso caso a musica nao seja encontrada.
		TraceLog(LOG_WARNING, "Musica de fundo nao encontrada!");
	}
	
	//------------------------------------------------------------------
	// INSTANCIAMENTO DO JOGO
	//------------------------------------------------------------------
	
	// Garante que o destrutor de Game execute
	// antes de fechar o dispositivo de audio.
	{
		
		// Classe que controla a partida.
		Game game;
		
		//--------------------------------------------------------------
		// GAME LOOP
		//--------------------------------------------------------------
		
		while (!WindowShouldClose()) {
			
			// Atualiza o buffer da musica de fundo.
			// Mantem a musica tocando durante o jogo.
			if (musicLoaded) {
				UpdateMusicStream(bgMusic);
			}
			
			// Obtem o tempo em segundos do ultimo quadro.
			float deltaTime = GetFrameTime();
			
			// Atualiza a logica antes de desenhar.
			game.Update(deltaTime);
			
			//----------------------------------------------------------
			// INICIO DA RENDERIZACAO
			//----------------------------------------------------------
			
			BeginDrawing();
			
			// Limpa o quadro anterior com fundo preto.
			ClearBackground(BLACK);
			
			// Desenha a tela correspondente ao estado do jogo.
			game.Draw();
			
			// Finaliza a renderizacao do quadro.
			EndDrawing();
		}
		
	} // Libera os recursos de Game, incluindo o som da explosao.
	
	//------------------------------------------------------------------
	// LIBERACAO DE MEMORIA
	//------------------------------------------------------------------
	
	if (musicLoaded) {
		
		// Interrompe a reproducao da musica de fundo.
		StopMusicStream(bgMusic);
		
		// Libera a memoria utilizada pela musica.
		UnloadMusicStream(bgMusic);
	}
	
	// Libera o dispositivo de audio.
	CloseAudioDevice();
	
	// Fecha a janela e libera os recursos graficos.
	CloseWindow();
	
	// Encerra o programa.
	return 0;
}


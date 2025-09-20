#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<conio.h> 
#include<windows.h>
#include<time.h>

//Definição de cores ANSI utilizadas
#define RESET   "\x1b[0m"
#define VERMELHO    "\x1b[31m"
#define VERDE   "\x1b[32m"
#define AMARELO  "\x1b[33m"
#define AZUL    "\x1b[36m"

//Struct para armazenar perguntas
typedef struct {
    char pergunta[1000];
    char dificuldade[10];
    char opcoes[3][100];
    char resposta_correta[100];
    int resposta_correta_int;
    char feedback[300];
    int pontuacao;
} Pergunta;

//Struct jogador
typedef struct {
    char nome[50];
    int pontuacao;    
}Jogador;

//Registo de data e hora de pontuação
typedef struct {
    char nome[50];
    int pontuacao;
    time_t data_hora;
    char hora_data[50];
}RegistoPontuacao;

//Limpar ecra
void limparEcra(){
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

//Apresentação menu Principal 
void menuPrincipal(){  
    char i = '*';
    int horizontal;

    for(horizontal = 1; horizontal <= 36; horizontal++){
        printf(AMARELO "%c" RESET, i);
        }
        printf(AMARELO"\n*"RESET"    Sistema de Quiz Interativo    "RESET AMARELO"*\n"RESET);

        for(horizontal = 1; horizontal <= 36; horizontal++){
            printf(AMARELO "%c" RESET, i);
        }
        printf("\n");
}

//Opções do Menu Principal
void opcoesMenuPrincipal(char *opcao) {
    char opcaoValida;
    
    do {
        printf("Selecione o que pretende executar:\n " AMARELO "(J)" RESET " Jogar\n " AMARELO "(A)" RESET " Adicionar pergunta\n " AMARELO "(P)" RESET " Consultar pontuacao\n " AMARELO "(R)" RESET " Consultar ranking\n " VERMELHO "(S) Sair "RESET"\n R.: ");
        *opcao = toupper(getch());  //Lê a tecla pressionada
        
        opcaoValida = (*opcao == 'J' || *opcao == 'A' || *opcao == 'P' || *opcao == 'R' || *opcao == 'S');
        
        if (!opcaoValida) {
            printf("\nOpção inválida, tente novamente.\n");
        }

    } while (!opcaoValida);  //Repete até que uma opção válida seja escolhida
    printf("%c\n", *opcao);
    limparEcra();
}

//Identificar jogador
void nomeJogador(Jogador *jogador) {
    printf("Introduza o seu nome: ");
    fgets(jogador->nome, sizeof(jogador->nome), stdin);
    jogador->nome[strcspn(jogador->nome, "\n")] = '\0';
    limparEcra();
    printf("Bem-vindo " AZUL "%s" RESET "!\n\n", jogador->nome);
    jogador->pontuacao = 0;
}

//Função para baralhar opções 
void baralharOpcoes(char opcoes[3][100], int num_opcoes) {
    for (int i = 0; i < 3; i++){
        int r = rand() % 3;
        char temp[250];
        strcpy(temp, opcoes[i]);
        strcpy(opcoes[i], opcoes[r]);
        strcpy(opcoes[r], temp);
    }
}

//Função para baralhar perguntas
void baralharPerguntas(int *indice, int tamanho) {
    for (int i = tamanho - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = indice[i];
        indice[i] = indice[j];
        indice[j] = temp;
    }
}

//Registar Pontuação
void registarPontuacao(Jogador *jogador, int pontuacao) {
    FILE *ficheiro = fopen("historico_pontuacao.txt", "a");

    char str_data_hora[20];

    time_t atual = time(NULL);
    time(&atual);

    strftime(str_data_hora, 20, "%d/%m/%y %H:%M", localtime(&atual));

    fprintf(ficheiro, "%s;%d;%s\n", jogador->nome, pontuacao, str_data_hora); //nome ; pontuação ; data hora
    fclose(ficheiro); 
}

//Registar Ranking
void registarRanking(Jogador *jogador) {
    FILE *ficheiro = fopen("ranking.txt", "a");

    fprintf(ficheiro, "%s %d\n", jogador->nome, jogador->pontuacao);
    fclose(ficheiro); 
}

//Comparar pontuação
int compararPontuacao(const void *a, const void *b) {
    return ((Jogador*)b)->pontuacao - ((Jogador*)a)->pontuacao;
}

//Consultar Ranking
void consultarRanking(){
    FILE *ficheiro = fopen("ranking.txt", "r");

    Jogador jogadores[100];
    int count = 0;

    while (fscanf(ficheiro, "%s %d", jogadores[count].nome, &jogadores[count].pontuacao) == 2) { //Lê o nome e a pontuação dentro do respetivo arquivo
        count++;
    }

    fclose(ficheiro);

    qsort(jogadores, count, sizeof(Jogador), compararPontuacao); //Ordena consoante a pontuação 

    printf(AMARELO "***** Ranking Top 10 *****\n" RESET);
    for (int i = 0; i < count && i < 10; i++) { //Apenas os 10 melhores
        printf(AMARELO "%d." RESET " %s - %d pontos\n", i + 1, jogadores[i].nome, jogadores[i].pontuacao);
    }
    printf("\nPrima qualquer tecla para voltar ao menu.\n");
    toupper(getch());
    limparEcra();
}

//Animação para perguntas
void animacao(){
    printf("A carregar as perguntas para o seu quiz...\n");
        Sleep(1500); //Animação de 1.5 segundos
        limparEcra();
};

// Função para mostrar a contagem decrescente no terminal
void temporizador(int segundos) {
    for (int i = segundos; i > 0; i--) {
        printf("\rTempo restante: %d segundos ", i); 
        fflush(stdout); //Para atualiza a contagem
        Sleep(1000); //Pausa de 1 segundo
    }
    printf("\rTempo esgotado!              \n");
}

//Perguntas nível fácil
void nivelFacil(Jogador *jogador) {
    FILE *ficheiro = fopen("nivel_facil.dat", "rb"); //lê o ficheiro binario
    Pergunta perguntas[1000];
    int num_perguntas = 0;
    char linha[300];

    // Ler perguntas do arquivo.dat
    while (fread(&perguntas[num_perguntas], sizeof(Pergunta), 1, ficheiro) == 1) { 

        num_perguntas++;
    }
    fclose(ficheiro);

    printf("Quantas perguntas deseja responder ? " VERMELHO "(Max.:%d)" RESET "\nR.: ", num_perguntas);
    scanf("%d", &num_perguntas);
    getchar(); //Limpa o enter deixado no buffer
    limparEcra();
    animacao();

    srand(time(NULL)); //Inicia a aleatoriedade das perguntas 

    int indice[10];

    for (int i = 0; i < num_perguntas; i++) indice[i] = i;
    baralharPerguntas(indice, num_perguntas);

    int pontos = 0;

    for (int i = 0; i < num_perguntas; i++) {
        int ind = indice[i];
        printf(VERDE "Pergunta %d:" RESET "\n%s\n", i+1, perguntas[ind].pergunta);
        printf(AMARELO "V)" RESET " Verdadeiro\n" AMARELO "F)" RESET " Falso\n");

        char resposta;
        int tempoMax = 20; //Tempo estipulado para o nivel facil

        //Inicia a contagem regressiva 
        time_t tempoInicio = time(NULL);  // Marca o tempo inicial
        int tempoRestante = tempoMax; 

        while(TRUE) {
            //Mostra a contagem regressiva
            tempoRestante = tempoMax - (time(NULL) - tempoInicio); // Calcula o tempo restante
            if (tempoRestante <= 0) {
                printf("\rTempo esgotado!\t\n");
                pontos -= 1; //Retira pontos 
                break;
            }
            printf("\rTempo restante: %d segundos ", tempoRestante);
            fflush(stdout); //Atualiza a tela

            if (kbhit()) {  //Verifica se foi pressionada alguma tecla
                resposta = toupper(getch()); 
                printf("%c\n", resposta);
                if (resposta == 'V' || resposta == 'F') {
                    break;  //Se a resposta for válida, sai do loop
                }
            }
        }
         //O tempo esgota ou o jogador responde, verifica a resposta
         if (tempoRestante > 0 && resposta == perguntas[ind].resposta_correta[0]) {
            printf(VERDE"Correto!\n\n" RESET);
            pontos += 2;
        } else if (tempoRestante > 0) {
            printf(VERMELHO "Errado!\n" RESET);
            pontos -= 1; //Retira pontos 
            Beep(750, 300); //Som Beep
            printf(AZUL "Feedback educativo:" RESET " %s\n\n", perguntas[ind].feedback);
        } else {
            printf("Tempo esgotado!\n");
        }
        Sleep(2000);
        limparEcra();
    }    

    jogador->pontuacao = pontos;
    printf(VERDE "\nPontuacao final:" RESET " %d\n\n", pontos);
    registarPontuacao(jogador, pontos);
    registarRanking(jogador);
    consultarRanking();
}

//Perguntas nível médio
void nivelMedio(Jogador *jogador){
    FILE *ficheiro = fopen("nivel_medio.dat", "rb"); //Lê o ficheiro binario
    Pergunta perguntas[1000];
    int num_perguntas = 0;
    char linha[300];

    while (fread(&perguntas[num_perguntas], sizeof(Pergunta), 1, ficheiro) == 1){

        num_perguntas++;
    }
    fclose(ficheiro);

    printf("Quantas perguntas deseja responder ? " VERMELHO "(Max.:%d)" RESET "\nR.: ", num_perguntas);
    scanf("%d", &num_perguntas);
    getchar();
    limparEcra();
    animacao();

    srand(time(NULL));

    int indice[num_perguntas];
    for (int i = 0; i < num_perguntas; i++) indice[i] = i;

    //Baralhar perguntas
    baralharPerguntas(indice, num_perguntas);

    int pontos = 0;
   
    for (int i = 0; i < num_perguntas; i++){
        int ind = indice[i];
        printf(AMARELO "Pergunta %d:" RESET "\n%s\n", i + 1, perguntas[ind].pergunta);
        printf(AMARELO "A)" RESET " %s\n", perguntas[ind].opcoes[0]);
        printf(AMARELO "B)" RESET " %s\n", perguntas[ind].opcoes[1]);
        printf(AMARELO "C)" RESET " %s\n", perguntas[ind].opcoes[2]);

        char resposta;
        int tempoMax = 15;//Tempo estipulado para nivel medio
        time_t tempoInicio = time(NULL);

        while(TRUE) {
            int tempoRestante = tempoMax - (int)(time(NULL) - tempoInicio);
            
            if (tempoRestante <= 0) {
                printf("\rTempo esgotado!\t\n");
                resposta = '\0';  // Considera resposta inválida
                pontos -= 2; //Retira pontos
                break;
            }
        
            printf("\rTempo restante: %d segundos ", tempoRestante);
            fflush(stdout);
        
            if(_kbhit()){
                resposta = toupper(_getch());
                printf("\n%c\n", resposta); // Mostra a tecla pressionada
                break;
            }
            Sleep(1000); //Espera 1 segundo antes de atualizar o tempo
        }

        if (resposta == perguntas[ind].resposta_correta[0]) {
            printf(VERDE "Correto!\n\n" RESET);  
            pontos += 5;
            Sleep(1000);
            limparEcra();
        } else {
            printf(VERMELHO "Errado!\n" RESET);
            Beep(750,300); 
            pontos -= 2; //Retira pontos
            printf(AZUL"Feedback educativo:" RESET " %s\n\n", perguntas[ind].feedback);
            Sleep(2000);
            limparEcra();
        }    
    }
    jogador->pontuacao = pontos;
    printf("\nPontuacao final: %d\n\n", pontos);
    registarPontuacao(jogador, pontos);
    registarRanking(jogador);
    consultarRanking();
}

//Perguntas nível difícil
void nivelDificil(Jogador *jogador) {
    FILE *ficheiro = fopen("nivel_dificil.dat", "rb"); //Lê o ficheiro binário
    Pergunta perguntas[1000];
    int num_perguntas = 0;
    char linha[300];

    // Ler perguntas do arquivo
    while (fread(&perguntas[num_perguntas], sizeof(Pergunta), 1, ficheiro) == 1){

        num_perguntas++;
    }
    fclose(ficheiro);

    printf("Quantas perguntas deseja responder ? " VERMELHO "(Max.:%d)" RESET "\nR.: ", num_perguntas);
    scanf("%d", &num_perguntas);
    getchar();
    limparEcra();
    animacao();

    srand(time(NULL));

    int indice[num_perguntas];
    
    for (int i = 0; i < num_perguntas; i++) indice[i] = i;

    baralharPerguntas(indice, num_perguntas);

    int pontos = 0;

    for (int i = 0; i < num_perguntas; i++){
        int ind = indice[i];
        printf(VERMELHO "Pergunta %d:" RESET "\n%s\n", i + 1, perguntas[ind].pergunta);

        char resposta_inserida[100];
        int tempoMax = 10;
        time_t tempoInicio = time(NULL);

        int respondeu = 0;
        int posicaoCursor = 0;

        while(TRUE){
            int tempoRestante = tempoMax - (int)(time(NULL) - tempoInicio);

            if (tempoRestante <= 0) {
                printf("\rTempo esgotado!\t\n");
                pontos -= 5;
                break;
            }

            printf("\rTempo restante: %d segundos ", tempoRestante);
            fflush(stdout);

        if (_kbhit()) {
            char c = _getch();
            if (c == '\r') { //Enter
                resposta_inserida[posicaoCursor] = '\0';
                respondeu = 1;
                printf("\n"); 
                break;
            } else if (c == '\b' && posicaoCursor > 0) {
                posicaoCursor--;
                resposta_inserida[posicaoCursor] = '\0';
                printf("\b \b"); //Remove último char do ecrã
            } else if (posicaoCursor < sizeof(resposta_inserida) - 1) {
                resposta_inserida[posicaoCursor++] = c;
                printf("%c", c); //Mostra o char inserido
            }
            }
            Sleep(100); //Verifica o input a cada 0.1s
        }
        if (strcmp(resposta_inserida, perguntas[ind].resposta_correta) == 0) {
            printf(VERDE "Correto!\n\n" RESET);
            pontos += 10; 
            Sleep(1000);
            limparEcra();
        } else {
            printf(VERMELHO "Errado!\n" RESET);
            pontos -= 5;
            Beep(750,300); 
            printf(AZUL"Feedback educativo:" RESET " %s\n\n", perguntas[ind].feedback);
            Sleep(2000);
            limparEcra();
        }
    }

    jogador->pontuacao = pontos;
    printf("\nPontuacao final: %d\n\n", pontos);
    registarPontuacao(jogador, pontos);
    registarRanking(jogador);
    consultarRanking();
}

//De .txt para .dat
void txtParaBin(const char *ficheiro_txt, const char *ficheiro_bin){ 
    FILE *ficheiroTxt = fopen(ficheiro_txt, "r");
    FILE *ficheiroBin = fopen(ficheiro_bin, "wb");

    if (!ficheiroTxt || !ficheiroBin) {
        printf("Erro ao abrir os ficheiros.\n");
        return;
    }

    char linha[1000];
    char dificuldade; 

    if (strstr(ficheiro_txt, "facil") != NULL) {
        dificuldade = 'F';  //Nivel fácil
    } else if (strstr(ficheiro_txt, "medio") != NULL) {
        dificuldade = 'M';  //Nivel médio
    } else if (strstr(ficheiro_txt, "dificil") != NULL) {
        dificuldade = 'D';  //Nivel difícil
    }

    // Lê cada linha do arquivo de txt
    while (fgets(linha, sizeof(linha), ficheiroTxt)) {
        Pergunta p;
        memset(&p, 0, sizeof(Pergunta));

        //Nivel facil (V ou F)
        if (dificuldade == 'F') {
            char *pergunta = strtok(linha, "|");
            char *resposta = strtok(NULL, "|");
            char *feedback = strtok(NULL, "\n");

            if (!pergunta || !resposta || !feedback) continue;

            strcpy(p.pergunta, pergunta);
            p.resposta_correta[0] = toupper(resposta[0]);
            strcpy(p.feedback, feedback);
            strcpy(p.dificuldade, "facil");
            p.pontuacao = 2;

        } 
        //Nivel medio (Escolha múltipla)
        else if (dificuldade == 'M') {
            char *pergunta = strtok(linha, "|");
            char *resposta = strtok(NULL, "|");
            char *opcaoA = strtok(NULL, "|");
            char *opcaoB = strtok(NULL, "|");
            char *opcaoC = strtok(NULL, "|");
            char *feedback = strtok(NULL, "\n");

            if (!pergunta || !resposta || !opcaoA || !opcaoB || !opcaoC || !feedback) 
                continue;

            strcpy(p.pergunta, pergunta);
            strcpy(p.opcoes[0], opcaoA);
            strcpy(p.opcoes[1], opcaoB);
            strcpy(p.opcoes[2], opcaoC);
            p.resposta_correta[0] = toupper(resposta[0]);
            strcpy(p.feedback, feedback);
            strcpy(p.dificuldade, "medio");
            p.pontuacao = 5;

        } 
        //Nivel dificil (Resposta numérica)
        else if (dificuldade == 'D') {
            char *pergunta = strtok(linha, "|");
            char *resposta = strtok(NULL, "|");
            char *feedback = strtok(NULL, "\n");

            if (!pergunta || !resposta || !feedback) continue;

            strcpy(p.pergunta, pergunta);
            strcpy(p.resposta_correta, resposta);
            strcpy(p.feedback, feedback);
            strcpy(p.dificuldade, "dificil");
            p.pontuacao = 10;
        }

        fwrite(&p, sizeof(Pergunta), 1, ficheiroBin); //Escreve a pergunta no arquivo binário
    }

    fclose(ficheiroTxt);
    fclose(ficheiroBin);
}

//Escolher dificuldade
void escolherDificuldade(Jogador jogador){
    char dificuldade;
        printf ("Escolha a dificuldade:\n " VERDE "(F)" RESET " Facil\n " AMARELO "(M)" RESET " Medio\n " VERMELHO "(D)" RESET " Dificil\n R.: ");
        dificuldade = toupper(getch());
        printf("%c\n", dificuldade);
        system("cls"); 

        switch(dificuldade){
            case 'F':
                nivelFacil(&jogador);
                break;
            case 'M':
                nivelMedio(&jogador);
                break;
            case 'D':
                nivelDificil(&jogador);
                break;
        }
}

//Adicionar perguntas ao ficheiro .txt
void addPergunta(FILE *ficheiro, Pergunta pergunta){
    char dificuldade;

    printf(AMARELO "***** Adicionar Pergunta *****\n\n" RESET);
    printf("A que nivel deseja adicionar a sua pergunta ?\n " VERDE "(F)" RESET " Facil\n " AMARELO "(M)" RESET " Medio\n " VERMELHO "(D)" RESET " Dificil\n R.: ");
    scanf(" %c", &dificuldade);
    dificuldade = toupper(dificuldade); 
    getchar();
    limparEcra();

    //Abre o ficheiro apropriado a cada nível
    if (dificuldade == 'F') {
        
        ficheiro = fopen("nivel_facil.txt", "a");
        printf("Escreva a sua pergunta no regime de " VERDE "Verdadeiro" RESET " ou " VERDE "Falso: " RESET);
        fgets(pergunta.pergunta, sizeof(pergunta.pergunta), stdin);
        pergunta.pergunta[strcspn(pergunta.pergunta, "\n")] = '\0'; //\0 para indicar o da string

        printf("Escreva a resposta correta (" VERDE "V" RESET " = Verdadeiro " VERDE "F" RESET " = Falso): ");
        scanf(" %c", &pergunta.resposta_correta);
        pergunta.resposta_correta[0] = toupper(pergunta.resposta_correta[0]);

        printf("Escreva o feedback educativo: "); //feedback educativo
        getchar();
        fgets(pergunta.feedback, sizeof(pergunta.feedback), stdin);
        pergunta.feedback[strcspn(pergunta.feedback, "\n")] = '\0';

        fprintf(ficheiro, "%s|%c|%s\n", pergunta.pergunta, pergunta.resposta_correta[0]);

    }else if (dificuldade == 'M') {
    
        ficheiro = fopen("nivel_medio.txt", "a");
        printf("Escreva a sua pergunta no regime de " AMARELO "escolha multipla" RESET ": ");
        fgets(pergunta.pergunta, sizeof(pergunta.pergunta), stdin);
        pergunta.pergunta[strcspn(pergunta.pergunta, "\n")] = '\0';

        for (int i = 0; i < 3; i++) {
            printf("Escreva a opcao " AMARELO "%c)" RESET ": ", 'A' + i);
            fgets(pergunta.opcoes[i], sizeof(pergunta.opcoes[i]), stdin);
            pergunta.opcoes[i][strcspn(pergunta.opcoes[i], "\n")] = '\0'; 
        }

        printf("Escreva a letra da resposta correta (" AMARELO "A,B" RESET " ou " AMARELO "C)" RESET ": ");
        scanf("%c", pergunta.resposta_correta);
        getchar(); 
        pergunta.resposta_correta[0] = toupper(pergunta.resposta_correta[0]);

        printf("Escreva o feedback educativo: ");
        getchar();
        fgets(pergunta.feedback, sizeof(pergunta.feedback), stdin);
        pergunta.feedback[strcspn(pergunta.feedback, "\n")] = '\0';

        fprintf(ficheiro, "%s|%c|%s|%s|%s|%s\n", pergunta.pergunta, pergunta.resposta_correta[0], pergunta.opcoes[0], pergunta.opcoes[1], pergunta.opcoes[2], pergunta.feedback);
        
    }else if (dificuldade == 'D') {

        ficheiro = fopen("nivel_dificil.txt", "a");
        printf("Escreva a sua pergunta no regime de " VERMELHO "pergunta numerica:" RESET " ");
        fgets(pergunta.pergunta, sizeof(pergunta.pergunta), stdin);
        pergunta.pergunta[strcspn(pergunta.pergunta, "\n")] = '\0';

        printf("Escreva a resposta correta: ");
        fgets(pergunta.resposta_correta, sizeof(pergunta.resposta_correta), stdin);
        pergunta.resposta_correta[strcspn(pergunta.resposta_correta, "\n")] = '\0';

        printf("Escreva o feedback educativo: ");
        fgets(pergunta.feedback, sizeof(pergunta.feedback), stdin);
        pergunta.feedback[strcspn(pergunta.feedback, "\n")] = '\0';

        fprintf(ficheiro, "%s|%s|%s\n", pergunta.pergunta, pergunta.resposta_correta, pergunta.feedback);

    } else {
        printf(VERMELHO "Dificuldade invalida.\n" RESET);
        return;
    }
    fclose(ficheiro);
    printf(VERDE "Pergunta adicionada com sucesso!\n\n" RESET);
    printf("Prima qualquer tecla para voltar ao menu.\n");
    toupper(getch());
    limparEcra();
}

//Consultar histórico de pontuação
void consultarPontuacao(FILE *ficheiro, Jogador jogador) {
    ficheiro = fopen("historico_pontuacao.txt", "r");
    RegistoPontuacao pontuacao;
    char linha[100];

    printf(AMARELO "***** Historico de Pontuacao *****\n\n" RESET);
    printf("Pontuacao de " AZUL "%s" RESET ":\n", jogador.nome);

    while (fgets(linha, sizeof(linha), ficheiro) != NULL) {
        sscanf(linha, "%[^;];%d;%[^\n]", pontuacao.nome, &pontuacao.pontuacao, pontuacao.hora_data);

        if (strcmp(pontuacao.nome, jogador.nome) == 0) {
            printf("- %d pontos a %s\n", pontuacao.pontuacao, pontuacao.hora_data);
        }
    }
    fclose(ficheiro);
    printf("Prima qualquer tecla para voltar ao menu.");
    toupper(getch());
    limparEcra();
}

int main(){  
    char opcao;
    FILE *ficheiro;
    Pergunta pergunta[0];
    Jogador jogador;

    menuPrincipal(); //Mostra o menu
    nomeJogador(&jogador); //Identifica o jogador

    do{
    opcoesMenuPrincipal(&opcao); //Mostra as opções do quizz

    switch(opcao){
        case 'J':
            escolherDificuldade(jogador); //Mostra as dificuldades
            txtParaBin("nivel_facil.txt", "nivel_facil.dat");//Usa o conversor de ficheiros
            txtParaBin("nivel_medio.txt", "nivel_medio.dat");
            txtParaBin("nivel_dificil.txt", "nivel_dificil.dat");
            break;
        case 'A':
            addPergunta(ficheiro, pergunta[0]);
            break;

        case 'P':
            consultarPontuacao(ficheiro, jogador);
            break;

        case 'R':
            consultarRanking(ficheiro, jogador);
            break;
        
        case 'S':
        printf(VERMELHO "Saiu do programa.\n" RESET "Agradeco a participacao no meu quiz.\n\n"); 
            break;
    }
    }while (opcao != 'S');
    return 0;
}
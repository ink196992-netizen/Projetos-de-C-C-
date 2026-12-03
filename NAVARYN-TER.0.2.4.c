#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>
#include<sys/statvfs.h>
#include<string.h>

void cabeca() {
    printf("\n  ===============\n");
    printf("    --NAVARYN--");
    printf("\n    --Terminal--");
    printf("\n  ===============\n");
}

void estrutura() {
    printf("\n====================\n");
}
void warning() {
    printf("\ndigite comando help,\n");
    printf("para ver outros comandos\n");
    printf("\nou digite help.sig,\n");
    printf("para ver siglas\n");
}
void separador() {
    printf("\n----------------------\n");
}

int max = 100;

int min = 1;

int c;

struct info_commando {
    char ver[100];
    char name[100];
    char status[100];
    char linguagem[100];
    int comandos;
    char criador[100];
};

struct CMD_list {
    char CMD[100];
    char DESC[100];
    };

struct SIG_list {
    char SIG[50];
    char CMD[100];
    };

struct CMD_list lista[] = {
    {"help","lista de comandos built-in"},
    {"info","Informações do sistema"},
    {"echo","repete o texto pós-comando"},
    {"clear","limpa a tela de comandos"},
    {"exit","sai e desliga o sistema"},
    {"search","pesquisa atravez do termo"},
    {"storage","mostra ROM ou RAM disponivel"},
    {"changelog","mostra mudanças da versão"},
    {"math","matematica basica do sistema"},
    {"randox","sorteia um numero aleatório"},
    {"game","jogos direto no terminal"}
    };
    
struct SIG_list lista2[] = {
    {"hl","help"},
    {"if","info"},
    {"ec","echo"},
    {"cl","clear"},
    {"xi","exit"},
    {"sr","search"},
    {"str","storage"},
    {"cha","changelog"},
    {"mt","math"},
    {"rx","randox"},
    {"gm","game"}
    };
    
struct info_commando informatic = {"0.2.4","Breeze-TER","L_V","C",11,"Giann de Melo"};

struct CMD_list *ptr = &lista;

struct SIG_list *ptr2 = &lista2;

void error() {
    printf("\nERRO 127: comando não existe bult-in,\n");
    printf("\n->'help' mostra lista de Built-in's\n");
    }

void info_CMD() {
    struct info_commando *prt = &informatic;
    estrutura();
    printf("\nNome do Sistema: %s\n",prt->name);
    printf("\nVersão: %s\n",prt->ver);
    printf("\nStatus: %s\n",prt->status);
    printf("\nLinguagem: %s\n",prt->linguagem);
    printf("\nQuantidade de comandos: %d\n",prt->comandos);
    printf("\nCriador do Sistema: %s\n",prt->criador);
    estrutura();
}

int sair_CMD(int *saida) {
    separador();
    printf("\nDESLIGANDO SISTEMA\n");
    *saida = 1;
}

void clear_CMD() {
    printf("\033[H\033[2J");
}

void echo_CMD(char texto[]) {
    printf("\n%s\n",texto);
}

void help_CMD() {
    estrutura();
    for(int i = 0; i < 11; i++) {
        printf("\n%s--(%s)\n",lista[i].CMD,lista[i].DESC);
        }
    estrutura();
    }

void sig_CMD() {
    estrutura();
    for( int i = 0; i < 11; i++) {
        printf("\n%s--(%s)\n",lista2[i].SIG,lista2[i].CMD);
        }
    estrutura();
    }

void search_CMD(char termo[]) {
    estrutura();
    for(int i = 0; i < 11; i++) {
        if(strstr(lista[i].CMD, termo) != NULL) {
            printf("\nBusca: %s \n",lista[i].CMD);
            }
        }
    estrutura();    
    }

void Rom_CMD() {
    estrutura();
    struct statvfs dados;
    if(statvfs("/storage/emulated/0",&dados) == 0) {
        unsigned long long total = (unsigned long long) dados.f_blocks * dados.f_frsize;
        unsigned long long livre = (unsigned long long) dados.f_bavail * dados.f_frsize;
        unsigned long long usado = total - livre;
        printf("\nROM Total: %.2fGB\n",total / 1073741824.0);
        printf("\nROM Livre: %.2fGB\n",livre / 1073741824.0);
        printf("\nROM Usado: %.2fGB\n",usado / 1073741824.0);
        printf("\nDirecão: (/storage/emulated/0)\n");
        }
    else {
        perror("\nERRO 2: não foi possivel ler ROM\n");
        printf("\n---acesso negado ou não existe\n");
        }    
    estrutura();    
    }    

void Ram_CMD() {
    estrutura();
    FILE *arquivo = fopen("/proc/meminfo", "r");
    char linha[256];
    unsigned long total = 0;
    unsigned long disponivel = 0;
    if(arquivo == NULL) {
        printf("\nERRO 2: não foi possivel ler RAM\n");
        printf("\n---acesso negado ou não existe\n");
        return;
        }
    while(fgets(linha,sizeof(linha),arquivo) != NULL) {
        if(sscanf(linha, "MemTotal: %lukB", &total) == 1) {
            }
        if(sscanf(linha, "MemAvailable: %lukB", &disponivel) == 1) {
            }
        }
    unsigned long usado = total - disponivel;
    printf("\nRAM total: %.2fGB\n",total / 1048576.0);  
    printf("\nRAM livre: %.2fGB\n",disponivel / 1048576.0);
    printf("\nRAM usado: %.2fGB\n",usado / 1048476.0);
    printf("\nDirecão: (/proc/meminfo)\n");
    fclose(arquivo);
    estrutura();
    }    

void changelog_CMD() {
    estrutura();
    printf("\nVersão: 0.2.4\n");
    printf("\n---Novidades---\n");
    printf("\nNão há Novidade de interface\n");
    printf("\n--Novos comandos--\n");
    printf("\n(game)\n");
    printf("\n-Mudanças-\n");
    printf("\nduas novas equações do comando math,\n");
    printf("\no comando randox recebeu tres novos -\n");
    printf("sufixos\n");
    printf("\ncomando search agora possui os -\n");
    printf("outros comandos, como randox & game\n");
    estrutura();
    }

void add_CMD() {
    int num1;
    int num2;
    int soma;
    estrutura();
    printf("\nNumero1: ");
    scanf("%d",&num1);
    printf("    + ");
    printf("\nNumero2: ");
    scanf("%d",&num2);
    while((c = getchar()) != '\n' && c != EOF);
    soma = num1 + num2;
    printf("\nResultado: %d",soma);
    estrutura();
    }

void sub_CMD() {
    int num1;
    int num2;
    int soma;
    estrutura();
    printf("\nNumero1: ");
    scanf("%d",&num1);
    printf("    - ");
    printf("\nNumero2: ");
    scanf("%d",&num2);
    while((c = getchar()) != '\n' && c != EOF);
    soma = num1 - num2;
    printf("\nResultado: %d",soma);
    estrutura();
    }
    
void mult_CMD() {
    int num1;
    int num2;
    int soma;
    estrutura();
    printf("\nNumero1: ");
    scanf("%d",&num1);
    printf("    × ");
    printf("\nNumero2: ");
    scanf("%d",&num2);
    while((c = getchar()) != '\n' && c != EOF);
    soma = num1 * num2;
    printf("\nResultado: %d",soma);
    estrutura();
    }    
    
void div_CMD() {
    int num1;
    int num2;
    int soma;
    estrutura();
    printf("\nNumero1: ");
    scanf("%d",&num1);
    printf("    ÷ ");
    printf("\nNumero2: ");
    scanf("%d",&num2);
    while((c = getchar()) != '\n' && c != EOF);
    if(num2 != 0) {
        soma = num1 / num2;
        printf("\nResultado: %d",soma);
        estrutura();
        }
    else {
        printf("\nERRO 136: Divisão de zero\n");  
        printf("\n---operação indefinida\n");
        estrutura();  
        }
    }

void pow_CMD() {
    int power;
    int num;
    estrutura();
    printf("numero: ");
    scanf("%d",&power);
    printf("    P");
    printf("\npotencia: ");
    scanf("%d",&num);
    while((c = getchar()) != '\n' && c != EOF);
    double soma = pow(power,num);
    printf("\nResultado: %.0f",soma);
    estrutura();
    }

void sqrt_CMD() {
    int QRT;
    estrutura();
    printf("Raiz: ");
    scanf("%d",&QRT);
    printf("    QR");
    while((c = getchar()) != '\n' && c != EOF);
    double soma = sqrt(QRT);
    printf("\nResultado: %.0f",soma);
    estrutura();
    }
    
void porc_CMD() {
    char colha[100];
    int valor;
    int porcentagem;
    estrutura();
    printf("Equação: ");
    fgets(colha, sizeof(colha), stdin);
    colha[strcspn(colha, "\n")] = '\0';
    if(strcmp(colha,"valor") == 0) {
        printf("\nValor: ");
        scanf("%d",&valor);
        printf("    %%");
        printf("\nporcentagem: ");
        scanf("%d",&porcentagem);
        while((c = getchar()) != '\n' && c != EOF);
        int valor_fin = valor * porcentagem / 100;
        printf("\nValor final: %d",valor_fin);
        }
    else if(strcmp(colha,"descont") == 0) {
        printf("\nValor: ");
        scanf("%d",&valor);
        printf("    %%");
        printf("\ndesconto: ");
        scanf("%d",&porcentagem);
        while((c = getchar()) != '\n' && c != EOF);
        int valor_fin = valor * porcentagem / 100;
        int result = valor - valor_fin;
        printf("\nValor final: %d",result);
        }   
    else if(strcmp(colha,"aument") == 0) {
        printf("\nValor: ");
        scanf("%d",&valor);
        printf("    %%");
        printf("\naumento: ");
        scanf("%d",&porcentagem);
        while((c = getchar()) != '\n' && c != EOF);
        int valor_fin = valor * porcentagem / 100;
        int result = valor + valor_fin;
        printf("\nValor final: %d",result); 
        }   
    else {
        printf("\nTipo desconhecido"); 
        printf("\nTipos: 'valor' 'descont' 'aument'"); 
        }  
    estrutura();
    }    
    
void mdar_CMD() {
    char colha[100];
    int valor;
    double numero;
    double soma;
    estrutura();
    printf("Numero de Valores: ");
    fgets(colha, sizeof(colha), stdin);
    if(sscanf(colha, "%d", &valor) == 1) {
        if(valor <= 0) {
            printf("\nERRO 136: Valor não pode ser zero");
            }
        else {    
            for(int i = 0; i < valor; i++) {
                printf("\nValor: ");
                scanf("%lf", &numero);
                soma += numero;
                }
            while((c = getchar()) != '\n' && c != EOF);    
            double media = soma / valor;
            printf("\nMedia: %.1f",media);    
            }
            
        }
    estrutura();
    }    
    
void randox_CMD() {
    srand(time(NULL));
    estrutura();
    int randox = rand() % (max - min + 1) + min;
    printf("Valor sorteado: %d",randox);
    estrutura();
    }
    
void randmax_CMD() {
    char entrada[50];
    int novo_max;
    estrutura();
    printf("Antigo valor maximo: %d\n",max);
    printf("\nNovo valor maximo: "); 
    fgets(entrada, sizeof(entrada), stdin);
    if(sscanf(entrada, "%d", &novo_max) == 1) {
        if(novo_max >= min) {
            max = novo_max;
            printf("\nMaximo atualizado para valor novo");
            }
        else {
            printf("\nErro 22: numero maximo e menor que minimo");
            }    
        }
    estrutura();
    }
    
void randmin_CMD() {
    char entrada[50];
    int novo_min;
    estrutura();
    printf("Antigo valor minimo: %d\n",min);
    printf("\nNovo valor minimo: ");
    fgets(entrada, sizeof(entrada), stdin);
    if(sscanf(entrada, "%d", &novo_min) == 1) {
        if(novo_min <= max) {
            min = novo_min;
            printf("\nMinimo atualizado para valor novo");
            }
        else {
            printf("\nErro 22: minimo e maior que maximo");
            }    
        }
    estrutura();
    }
    
void randlist_CMD() {
    int num;
    srand(time(NULL));
    estrutura();
    printf("Quantidade de numeros: ");   
    scanf("%d",&num);
    while((c  = getchar()) != '\n' && c != EOF);
    for(int i = 0; i < num; i++) {
        int randox = rand() % (max - min + 1) + min;
        printf("\nNumero sorteado: %d\n",randox);
        }
    estrutura();
    }

void guess_CMD() {
    int tent = 0;
    int guess = 0;
    srand(time(NULL));
    int numb = rand() % (max - min + 1) + min;
    estrutura();
    while(guess != numb) {
        printf("Escolha um numero: ");
        scanf("%d",&guess);
        if(guess == numb) {
            printf("\nAcertou o numero era: %d",numb); 
            printf("\nNumero de tentativas: %d",tent);
            }
        else if(guess >= numb) {
            printf("\nMenor\n");
            tent += 1;
            }    
        else if(guess <= numb) {
            printf("\nMaior\n");
            tent += 1;
            }    
        }
    estrutura();    
    }
    
void comandos() {
    int *saida = 0;
    while(saida == 0) {
        char comando[100];
        printf("\n> ");
        fgets(comando, sizeof(comando), stdin);
        comando[strcspn(comando, "\n")] = '\0';
        char *termo = strchr(comando, '.'); 
        if (termo != NULL) {
            *termo = '\0';
            termo++;
            }
        if(strcmp(comando,"info") == 0 || strcmp(comando,"if") == 0) {
            info_CMD();
        }
        else if(strcmp(comando,"exit") == 0 || strcmp(comando,"xi") == 0) {
            sair_CMD(&saida);
        }
        else if(strcmp(comando,"clear") == 0 || strcmp(comando,"cl") == 0) {
            clear_CMD();
        }
        else if(strcmp(comando,"echo") == 0 || strcmp(comando,"ec") == 0) {
            echo_CMD(termo != NULL ? termo: ".");
        }
        else if(strcmp(comando,"help") == 0 || strcmp(comando,"hl") == 0) {
            if(termo == NULL || termo[0] == '\0') {
                help_CMD();
                }
            else if(strcmp(termo,"sig") == 0) {
                sig_CMD();
                }
            }    
        else if(strcmp(comando,"search") == 0 || strcmp(comando,"sr") == 0) {
            if(termo != NULL && termo[0] != '\0') {
                search_CMD(termo);
                }
            else {
                printf("\nO comando 'search' requer um termo,");  
                printf("\nFormula: search.(termo)\n");  
                }
            }
        else if(strcmp(comando,"storage") == 0 || strcmp(comando,"str") == 0) {
            if(termo == NULL || termo[0] == '\0') {
                printf("\nO comando 'storage' requer um sufixo,");
                printf("\nFormula: storage.(sufixo)\n");
                }
            else if(strcmp(termo,"rom") == 0) {
                Rom_CMD();   
                }
            else if(strcmp(termo,"ram") == 0) {
                Ram_CMD();   
                }
            else {
                printf("\nSufixo desconhecido");   
                printf("\nSufixos: 'rom' 'ram'\n"); 
                }
            }    
        else if(strcmp(comando,"changelog") == 0 || strcmp(comando,"cha") == 0) {
             changelog_CMD();
             }   
        else if(strcmp(comando,"math") == 0 || strcmp(comando,"mt") == 0) {
            if(termo == NULL || termo[0] == '\0') {
                printf("\nO comando 'math' requer um sufixo,");
                printf("\nFormula: math.(sufixo)\n"); 
                }
            else if(strcmp(termo,"add") == 0) {
                add_CMD();
                }
            else if(strcmp(termo,"sub") == 0) {
                sub_CMD();
                }    
            else if(strcmp(termo,"mult") == 0) {
                mult_CMD();
                }    
            else if(strcmp(termo,"div") == 0) {
                div_CMD();
                }    
            else if(strcmp(termo,"pow") == 0) {
                pow_CMD();
                }    
            else if(strcmp(termo,"sqrt") == 0) {
                sqrt_CMD();
                }
            else if(strcmp(termo,"porc") == 0) {
                porc_CMD();
                }    
            else if(strcmp(termo,"mdar") == 0) {
                mdar_CMD();
                }
            else {
                printf("\nSufixo desconhecido");
                printf("\nSufixos: 'add' 'sub' 'mult' 'div' 'pow' 'sqrt' 'porc' 'mdar'\n");
                }    
            }
        else if(strcmp(comando,"randox") == 0 || strcmp(comando,"rx") == 0) {
            if(termo == NULL || termo[0] == '\0') {
                randox_CMD();
                }
            else if(strcmp(termo,"max") == 0) {
                randmax_CMD();
                }
            else if(strcmp(termo,"min") == 0) {
                randmin_CMD();
                }        
            else if(strcmp(termo,"rlist") == 0) {
                randlist_CMD();
                }    
            else {
                printf("\nSufixo desconhecido");
                printf("\nSufixos: 'max' 'min' 'rlist'\n");
                }    
            }
        else if(strcmp(comando,"game") == 0 || strcmp(comando,"gm") == 0) {
            if(termo == NULL || termo[0] == '\0') {
                printf("\nO comando 'game' requer um sufixo,");
                printf("\nFormula: game.(sufixo)");
                }
            else if(strcmp(termo,"guess") == 0) {
                guess_CMD();
                }   
            else {
                printf("\nSufixo desconhecido,");
                printf("\nSufixos: 'guess'");
                }    
            }        
        else {
            error();
            }    
    }
}

int main() {
    cabeca();
    warning();
    separador();
    comandos();
    return 0;
}
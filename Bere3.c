#include <stdio.h>
#include <stdlib.h>

/* ========Structs======== */
//Clientes
/* Armazena os dados de cada cliente cadastrado.
   O codigo e gerado automaticamente (sequencial).
   Os demais campos sao informados pelo usuario. */
typedef struct Clientes{
    int codigo; // codigo unico do cliente
    char nomeCompleto[80]; // nome completo do cliente
    char nomeSocial[80]; // nome social
    char cPF[15]; // CPF do cliente
    char rua_numero[100]; // endereco
    char bairro[50]; // bairro do cliente
    char celular[20]; // celular
}Clientes;

//Produtos
/* Armazena os dados de cada produto cadastrado.
   O precoVenda e calculado automaticamente com base
   no precoCompra e na margemLucro informados. */
typedef struct Produtos{
    int codigo; // codigo unico do produto
    char nomeProduto[80]; // nome do produto
    char categoria[30]; // categoria: Alimento, Material de Limpeza ou Padaria
    float precoCompra; // preco pago na compra do produto
    float margemLucro; // percentual de lucro desejado
    float precoVenda; // preco de venda (calculado: precoCompra + margem)
    int estoque; // quantidade atual em estoque
    int estoqueMinimo; // quantidade minima antes de emitir alerta
}Produtos;

// Item Venda
/* Representa um item (produto) dentro do carrinho de compras.
   Cada venda pode ter ate 50 itens (vetor na struct Venda). */
typedef struct ItemVenda{
    int codigoProduto; // codigo do produto vendido
    char nomeProduto[80]; // nome copiado do produto no momento da venda
    float precoVenda;  // preco no momento da venda
    int quantidade;  // quantidade comprada
    float totalItem; // total do item (precoVenda * quantidade)
}ItemVenda;

// Venda
/* Armazena todos os dados de uma venda completa.
   Contem um vetor de ItemVenda para guardar os produtos
   comprados nessa venda. O status indica se a venda
   foi paga ('p') ou esta em aberto ('a'). */
typedef struct Venda{
    int numVenda; // numero identificador da venda
    //Vetor da struct ItemVenda. 
    ItemVenda itens[50]; /* Cada venda armazena seus proprios produtos comprados.Cada posicao do vetor representa um item da venda. */
    int numItens; // quantidade de itens adicionados no carrinho
    float totalCarrinho; // soma de todos os itens sem desconto
    float desconto; // percentual de desconto aplicado
    float totalFinal; // valor final apos desconto
    char status; // 'a' = aberto, 'p' = pago
}Venda;

//Pagamento
typedef struct Pagamento{
    int numVenda; // numero da venda que foi paga
    float valorPago; // valor total pago
    int tipo;   // 1 = dinheiro, 2 = cartao, 3 = dinheiro+cartao 
}Pagamento;

//variavel global
Clientes *cliente = NULL; 
/* Cria um ponteiro chamado cliente do tipo Clientes.
Ele vai armazenar o endereco de memoria dos clientes cadastrados.
Comeca com NULL porque ainda nao existe nenhum cliente salvo. */
Produtos *produto = NULL;
/* Cria um ponteiro chamado produto do tipo Produtos.
Ele sera usado como vetor dinamico para armazenar os produtos.
Comeca vazio apontando para NULL. */
Venda *venda = NULL;
/* Cria um ponteiro chamado venda do tipo Venda.
Ele vai guardar o endereco das vendas cadastradas dinamicamente.
No inicio aponta para NULL porque nao existe nenhuma venda. */
Pagamento *pagamento = NULL;
/* Cria um ponteiro chamado pagamento do tipo Pagamento.
Ele sera usado para armazenar os pagamentos dinamicamente.
Comeca vazio apontando para NULL. */

int quantidadeCliente = 0; // total de clientes cadastrados
int quantidadeProduto = 0; // total de produtos cadastrados
int quantidadeVenda = 0; // total de vendas realizadas
int quantidadePagamento = 0; // total de pagamentos registrados

float valorAberturaCaixa = 0; // valor informado na abertura do caixa
float totalretirada = 0; // acumula o total de sangrias do dia
int caixaAberto = 0; // 0 = fechado, 1 = aberto


/* ========Prototipo das Funções======== */
//Declaracao antecipada de todas as funcões para que o compilador as reconheca antes de serem chamadas

void menuPrincipal();
void menuCadastro();
void menuVendas();
void menuRelatorios();

void cadastroCliente();
void cadastroProduto();

void novaVenda();
void processarPagamento(int indiceVenda);
void pagarVendaAberta();
void retiradaCaixa();

void abrirCaixa();
void fecharCaixa();


void listagemClientes();
void listagemProdutos();
void listagemVendas();

int buscarProduto(int codigo);
void exibirProduto();

void salvarInformacao();
void carregarInformacao();

// main
int main(){
    
    carregarInformacao(); // tenta carregar dados de arquivos anteriores

    menuPrincipal(); // exibe o menu

    // libera a memoria alocada dinamicamente antes de encerrar
    free(cliente);
    free(produto);
    free(venda);
    free(pagamento);

    return 0;
}

// Menu Principal

void menuPrincipal(){
    
    int opMenuPrincipal, save;

    do
    {
        printf("\n======== MENU PRINCIPAL ========\n");
        printf("    1 - Cadastros              \n");
        printf("    2 - Vendas                 \n");
        printf("    3 - Abertura de Caixa      \n");
        printf("    4 - Fechamento de Caixa    \n");
        printf("    5 - Relatorios             \n");
        printf("    6 - Sair                   \n");
        printf("================================\n");
        scanf("%d", &opMenuPrincipal); // le a opcao do usuario

        switch (opMenuPrincipal)
        {
        case 1:
            menuCadastro(); // abre submenu de cadastros
            break;
        case 2:
            menuVendas(); // abre submenu de vendas
            break;
        case 3:
            abrirCaixa(); // abertura do caixa
            break;
        case 4:
            fecharCaixa(); // fechamento do caixa
            break;
        case 5:
            menuRelatorios(); // abre submenu de relatorios
            break;
        case 6:
            printf("Saindo...\n"); // encerra o loop (finalizar o programa)
            break;
        
        default:
            printf("Opcao invalida!\n");
            break;
        }

    } while (opMenuPrincipal != 6); // repete ate escolher sair

    //Pergunta se quer salvar as coisas antes de sair
    printf("Deseja salvar as informcao (clientes, produtos, vendas e pagamentos)? \n");
    printf("1 - Sim 2 - Nao\n");
    scanf("%d", &save);

    if(save == 1){
        salvarInformacao(); // grava os dados em arquivos
    }

    printf("Fim de expediente...\n");
    
}

// Menu de Cadastro
/* Submenu para cadastro de clientes e produtos.
   Fica em loop ate o usuario escolher voltar */
void menuCadastro(){
    
    int opCadastro;

    do{
        printf("\n======== Menu Casdastro ========\n");
        printf("    1.1 - Cadastro de Clientes  \n");
        printf("    1.2 - Cadastro de Produtos  \n");
        printf("    1.3 - Retornar Menu Principal\n");
        printf("================================\n");
        printf("Digite apenas o segundo numero:\n");
        scanf("%d", &opCadastro);

        switch (opCadastro)
        {
        case 1:
            cadastroCliente(); // cadastra um novo cliente
            break;
        case 2:
            cadastroProduto(); // cadastra um novo produto
            break;
        case 3: // volta ao menu principal
            break;
        default:
            printf("Opcao invalida!\n");
            break;
        }
    }while(opCadastro != 3); // repete ate escolher voltar
}

// Menu de VEndas
/* Submenu para operacoes de venda.
   Permite nova venda, sangria e pagamento de
   vendas em aberto. Fica em loop ate voltar */
void menuVendas(){

    int opVenda;

    do
    {
        printf("\n======== MENU VENDAS ========\n");
        printf("    2.1 - Nova Venda          \n");
        printf("    2.2 - Retirada de Caixa   \n");
        printf("    2.3 - Pagamento           \n");
        printf("    2.4 - Voltar              \n");
        printf("=============================\n");
        printf("Digite apenas o segundo numero: ");
        scanf("%d", &opVenda);

        switch (opVenda)
        {
        case 1:
            novaVenda(); // inicia uma nova venda
            break;
        case 2:
            retiradaCaixa(); // faz retirada/sangria do caixa
            break;
        case 3:
            pagarVendaAberta(); // paga venda em aberto
            break;
        case 4: // volta ao menu principal
            break;
        default:
            printf("Opcao invalida!\n");
            break;
        }
    } while (opVenda != 4); // repete ate escolher voltar
    


}

// Menu de Relatorios
/* Submenu para exibir listagens do sistema.
   Fica em loop ate o usuario escolher voltar */
void menuRelatorios(){

    int opRelatorio;

    do
    {
        printf("\n======== RELATORIOS ========\n");
        printf("    5.1 - Listagem de Clientes\n");
        printf("    5.2 - Listagem de Produtos\n");
        printf("    5.3 - Listagem de Vendas  \n");
        printf("    5.4 - Voltar              \n");
        printf("============================\n");
        printf("Digite apenas o segundo numero: ");
        scanf("%d", &opRelatorio);

        switch (opRelatorio)
        {
        case 1:
            listagemClientes(); // lista todos os clientes
            break;
        case 2:
            listagemProdutos(); // lista todos os produtos
            break;
        case 3:
            listagemVendas(); // lista todas as vendas
            break;
        case 4: // volta ao menu principal
            break;
        default:
        printf("Opcao invalida!\n");
            break;
        }

    } while (opRelatorio != 4); // repete ate escolher voltar
    

}

// CADASTRO DOS CLIENTES
/* Cadastra um novo cliente no sistema.
   Usa malloc na primeira vez e realloc nas demais
   para expandir o vetor dinamicamente. */
void cadastroCliente(){

    /* Alocacao dinamica: na primeira vez usa malloc para criar espaço na memoria.
    Nas proximas vezes usa realloc para aumentar o vetor dinamico. */
    if(quantidadeCliente == 0){
        cliente = malloc(sizeof(Clientes));
    }
    else{
        // expande o vetor para caber mais um cliente
        cliente = realloc(cliente, (quantidadeCliente + 1) * (sizeof(Clientes)));
    }

    if(cliente == NULL){ // verifica se a alocacao falhou
        printf("Erro de alocacao de memoria!\n");
        return;
    }

    // gera o codigo do cliente (ex: clinte 1, 2, 3...)
    cliente[quantidadeCliente].codigo = quantidadeCliente + 1;

    // leitura dos dados do cliente
    printf("Nome Completo: \n");
    scanf(" %[^\n]", cliente[quantidadeCliente].nomeCompleto);

    printf("Nome Social: \n");
    scanf(" %[^\n]", cliente[quantidadeCliente].nomeSocial);

    printf("CPF: \n");
    scanf(" %[^\n]", cliente[quantidadeCliente].cPF);

    printf("Rua e numero: \n");
    scanf(" %[^\n]", cliente[quantidadeCliente].rua_numero);

    printf("Bairro: \n");
    scanf(" %[^\n]", cliente[quantidadeCliente].bairro);

    printf("Celular: \n");
    scanf(" %[^\n]", cliente[quantidadeCliente].celular);

    quantidadeCliente++; // incrementa o contador de clientes
        
    printf("Cliente %d cadastrado com sucesso!\n", quantidadeCliente);

}

// CADASTRO DOS PRODUTOS
// Cadastra um novo produto no sistema.
void cadastroProduto(){

    /* Alocacao dinamica: na primeira vez usa malloc para criar espaço na memoria.
    Nas proximas vezes usa realloc para aumentar o vetor dinamico. */
    if(quantidadeProduto == 0){
        produto = malloc(sizeof(Produtos)); // aloca espaco para 1 produto
    }
    else{
        // expande o vetor para caber mais um produto
        produto = realloc(produto, (quantidadeProduto + 1) * (sizeof(Produtos)));
    }
 
    if(produto == NULL){ // verifica se a alocacao falhou
        printf("Erro de alocacao de memoria!\n");
        return;
    }

    // codigo do produto comeca em 1000 e ao vai aumentando 
    produto[quantidadeProduto].codigo = quantidadeProduto + 1000;

    // leitura dos dados do produto
    printf("Nome do Produto: ");
    scanf(" %[^\n]", produto[quantidadeProduto].nomeProduto);

    printf("Categoria (Alimento, Material de Limpeza, Padaria): ");
    scanf(" %[^\n]", produto[quantidadeProduto].categoria);

    printf("Preco de Compra: ");
    scanf("%f", &produto[quantidadeProduto].precoCompra);

    printf("Margem de Lucro (porcentagem): ");
    scanf("%f", &produto[quantidadeProduto].margemLucro);

    // calcula o preco de venda: precoCompra + (precoCompra * margem / 100)
    produto[quantidadeProduto].precoVenda = (produto[quantidadeProduto].precoCompra + (produto[quantidadeProduto].precoCompra * produto[quantidadeProduto].margemLucro) / 100);

    printf("Quantidade em estoque: "); // define a quantidade que tem no estoque
    scanf("%d", &produto[quantidadeProduto].estoque);

     /* define a quantidade minima que pode ter no estoque 
     quando chegar nessa quantidade minima a bere/usuario recebe um aviso */
    printf("Estoque minimo: ");
    scanf("%d", &produto[quantidadeProduto].estoqueMinimo);

    quantidadeProduto++; // incrementa o contador de produtos

    printf("Produto %d cadastrado com sucesso!\n", quantidadeProduto);

}

// Nova Venda
/* Realiza uma nova venda com carrinho de compras.
   O usuario adiciona produtos pelo codigo, informa
   a quantidade e pode continuar adicionando itens.
   Ao finalizar, exibe o resumo, aplica desconto
   e encaminha para o processamento do pagamento. */
void novaVenda(){

    char continuar = 's'; // controla o loop do carrinho
    int cod; // codigo do produto informado
    int idx; // indice do produto encontrado no vetor
    int qtd; // quantidade desejada
    int pos;  // posicao do item no carrinho

    // bloqueia venda se o caixa nao estiver aberto
    if(caixaAberto == 0){
        printf("\nATENCAO: Abra o caixa antes de fazer vendas!\n");
        return;
    }

    // bloqueia venda se nao houver produtos cadastrados
    if(quantidadeProduto == 0){
        printf("\nNenhum produto cadastrado!\n");
        return;
    }

    /* Alocacao dinamica: na primeira vez usa malloc para criar espaço na memoria.
    Nas proximas vezes usa realloc para aumentar o vetor dinamico. */
    if(quantidadeVenda == 0){
        venda = malloc(sizeof(Venda)); // primeira venda
    }
    else{
        venda = realloc(venda, (quantidadeVenda + 1) * sizeof(Venda)); // demais vendas
    }

    if(venda == NULL){ // verifica se a alocacao falhou
        printf("Erro de alocacao de memoria!\n");
        return;
    }

    // inicializa os dados da nova venda
    venda[quantidadeVenda].numVenda      = quantidadeVenda + 1; // numero sequencial
    venda[quantidadeVenda].numItens      = 0; // começa sem itens
    venda[quantidadeVenda].totalCarrinho = 0; // total zerado
    venda[quantidadeVenda].desconto      = 0; // sem desconto
    venda[quantidadeVenda].totalFinal    = 0; // total final zerado
    venda[quantidadeVenda].status        = 'a'; // começa em aberto

    // loop principal do carrinho de compras
    while(continuar == 's' || continuar == 'S'){
 
        printf("\n======== NOVA VENDA #%d ========\n", venda[quantidadeVenda].numVenda);
        exibirProduto(); // mostra a tabela de produtos disponiveis
 
        // Mostra itens ja no carrinho
        if(venda[quantidadeVenda].numItens > 0){
            printf("\n-- Carrinho atual --\n");
            for(int i = 0; i < venda[quantidadeVenda].numItens; i++){
                printf("  %-20s x%d  R$ %.2f\n",
                       venda[quantidadeVenda].itens[i].nomeProduto,
                       venda[quantidadeVenda].itens[i].quantidade,
                       venda[quantidadeVenda].itens[i].totalItem);
            }
            printf("  Total ate agora: R$ %.2f\n", venda[quantidadeVenda].totalCarrinho);
        }
 
        printf("\nInforme o codigo do produto: ");
        scanf("%d", &cod);  // le o codigo do produto
 
        idx = buscarProduto(cod); // busca o produto pelo codigo
 
        if(idx == -1){ // produto nao encontrado
            printf("Produto nao encontrado!\n");
            continue; // volta ao inicio do loop
        }
 
        // nao deixa vender com estoque zerado
        if(produto[idx].estoque == 0){
            printf("ATENCAO: Produto '%s' com estoque ZERADO. Venda nao permitida!\n",
                   produto[idx].nomeProduto);
            continue; // volta ao inicio do loop
        }
 
        printf("Informe a quantidade: ");
        scanf("%d", &qtd); // le a quantidade que deseja
 
        // quantidade maior que o estoque
        if(qtd > produto[idx].estoque){
            printf("ATENCAO: Voce deseja vender %d produto(s). Ha somente %d em estoque! Continuar? (s/n): ",
                   qtd, produto[idx].estoque);
            char resp;
            scanf(" %c", &resp);
            if(resp != 's' && resp != 'S') continue; // cancela esse item
            qtd = produto[idx].estoque; // ajusta para o maximo disponivel
        }
 
        // Adiciona o item no carrinho
        pos = venda[quantidadeVenda].numItens; // posicao livre no vetor de itens
 
        venda[quantidadeVenda].itens[pos].codigoProduto = produto[idx].codigo; // copia o codigo
        venda[quantidadeVenda].itens[pos].precoVenda    = produto[idx].precoVenda; // copia o preco
        venda[quantidadeVenda].itens[pos].quantidade    = qtd; // quantidade comprada
        venda[quantidadeVenda].itens[pos].totalItem     = produto[idx].precoVenda * qtd; // calcula total
 
        // Copia o nome do produto para o item
        int k = 0;
        while(produto[idx].nomeProduto[k] != '\0' && k < 79){
            venda[quantidadeVenda].itens[pos].nomeProduto[k] = produto[idx].nomeProduto[k];
            k++;
        }
        venda[quantidadeVenda].itens[pos].nomeProduto[k] = '\0'; // finaliza a string
 
        venda[quantidadeVenda].totalCarrinho += venda[quantidadeVenda].itens[pos].totalItem; // atualiza total
        venda[quantidadeVenda].numItens++; // incrementa o contador de itens
 
        produto[idx].estoque -= qtd; // diminui do estoque a quantidade vendida
 
        // alerta estoque minimo
        if(produto[idx].estoque <= produto[idx].estoqueMinimo){
            printf("[!] ALERTA: Estoque de '%s' atingiu o minimo! (%d restantes)\n", produto[idx].nomeProduto, produto[idx].estoque);
        }

        printf("Novo item no carrinho? (s/n): "); // pergunta se adiciona mais itens
        scanf(" %c", &continuar);
    }
 
    // cancela a venda se nenhum item foi adicionado
    if(venda[quantidadeVenda].numItens == 0){
        printf("Nenhum item adicionado. Venda cancelada.\n");
        return;
    }
 
    // Resumo do carrinho
    printf("\n======== RESUMO DO CARRINHO ========\n");
    printf("%-6s %-20s %10s %5s %10s\n", "Cod", "Produto", "Preco", "Qtd", "Total");
    printf("----------------------------------------------------\n");
 
    for(int i = 0; i < venda[quantidadeVenda].numItens; i++){
        printf("%-6d %-20s R$ %7.2f %5d R$ %7.2f\n",
               venda[quantidadeVenda].itens[i].codigoProduto,
               venda[quantidadeVenda].itens[i].nomeProduto,
               venda[quantidadeVenda].itens[i].precoVenda,
               venda[quantidadeVenda].itens[i].quantidade,
               venda[quantidadeVenda].itens[i].totalItem);
    }
 
    printf("----------------------------------------------------\n");
    printf("Total carrinho: R$ %.2f\n", venda[quantidadeVenda].totalCarrinho);
 
     // aplica desconto se informado (diferente de zero)
    printf("Ha desconto? Informe 0 (nao) ou o percentual concedido: ");
    scanf("%f", &venda[quantidadeVenda].desconto);
 
    if(venda[quantidadeVenda].desconto > 0){
        // calcula total com desconto: totalCarrinho * (1 - desconto/100)
        venda[quantidadeVenda].totalFinal = venda[quantidadeVenda].totalCarrinho * (1.0 - venda[quantidadeVenda].desconto / 100.0);
    }
    else{
        venda[quantidadeVenda].totalFinal = venda[quantidadeVenda].totalCarrinho; // sem desconto
    }
 
    printf("Total final: R$ %.2f\n", venda[quantidadeVenda].totalFinal);
 
    quantidadeVenda++; // confirma a venda incrementando o contador
 
    processarPagamento(quantidadeVenda - 1); // encaminha para o pagamento
    
}

// Processar Pagamento
/* Gerencia o pagamento de uma venda.
   Recebe o indice da venda no vetor global.
   Suporta pagamento em dinheiro (com troco),
   cartao e pagamento misto (dinheiro + cartao).
   Se o pagamento for confirmado, marca a venda como paga */
void processarPagamento(int indiceVenda){

    int opcao;
    float recebido;
    int conf;
    int confmisto;
    float emDinheiro;

    printf("\n======== PAGAMENTO ========\n");
    printf("Venda #%d  Total: R$ %.2f\n",
           venda[indiceVenda].numVenda,
           venda[indiceVenda].totalFinal);
    printf("1 - Pagamento em dinheiro\n");
    printf("2 - Pagamento no cartao\n");
    printf("3 - Pagamento dinheiro + cartao\n");
    printf("4 - Voltar (venda fica em aberto)\n");
    printf("Opcao: ");
    scanf("%d", &opcao); // le a forma de pagamento
 
    if(opcao == 4){  // usuario optou por deixar em aberto
        printf("Venda ficara em aberto.\n");
        return;
    }
 
    // alocacao dinamica: expande o vetor de pagamentos em +1
    if(quantidadePagamento == 0){
        pagamento = malloc(sizeof(Pagamento)); // primeiro pagamento
    }
    else{
        pagamento = realloc(pagamento, (quantidadePagamento + 1) * sizeof(Pagamento));
    }
 
    if(pagamento == NULL){  // verifica se a alocacao falhou
        printf("Erro de alocacao de memoria!\n");
        return;
    }
 
    // preenche os dados do pagamento
    pagamento[quantidadePagamento].numVenda  = venda[indiceVenda].numVenda; // vincula a venda
    pagamento[quantidadePagamento].valorPago = venda[indiceVenda].totalFinal; // valor total
    pagamento[quantidadePagamento].tipo = opcao; // 1, 2 ou 3
 
    if(opcao == 1){
 
        // Dinheiro
        printf("Valor recebido: R$ ");
        scanf("%f", &recebido);
 
        if(recebido < venda[indiceVenda].totalFinal){ // valor insuficiente
            printf("Valor insuficiente! Venda ficara em aberto.\n");
            return;
        }
 
        printf("Troco: R$ %.2f\n", recebido - venda[indiceVenda].totalFinal); // calcula troco
 
    }
    else if(opcao == 2){
 
        // Cartao
        printf("Confirme na maquininha (1 = OK / 0 = Falhou): ");
        scanf("%d", &conf); // le a confirmacao do cartao
 
        if(conf != 1){
            printf("Pagamento no cartao falhou. Venda em aberto.\n");
            return;
        }
 
    }
    else if(opcao == 3){
 
        // Dinheiro + Cartao
        printf("Valor em dinheiro: R$ ");
        scanf("%f", &emDinheiro);
 
        float restante = venda[indiceVenda].totalFinal - emDinheiro;
        printf("Valor restante no cartao: R$ %.2f\n", restante);
        printf("Confirme o cartao (1 = OK / 0 = Falhou): ");
        scanf("%d", &confmisto); // le a confirmacao do cartao
 
        if(confmisto != 1){ // cartao nao confirmado
            printf("Pagamento no cartao falhou. Venda em aberto.\n");
            return;
        }
 
    }
    else{
        printf("Opcao invalida!\n");
        return;
    }
 
    venda[indiceVenda].status = 'p'; // marca a venda como paga
    quantidadePagamento++; // incrementa o contador de pagamentos
    printf("Pagamento registrado com sucesso!\n");

}

// Pagar Vendas em Aberto
/*  Lista todas as vendas com status 'a' (aberto) e permite que o usuario selecione uma para pagar. */
void pagarVendaAberta(){

    int num;

    printf("\n======== VENDAS EM ABERTO ========\n");
 
    int achou = 0; //  para saber se encontrou alguma venda em aberto
 
    // percorre todas as vendas procurando as em aberto
    for(int i = 0; i < quantidadeVenda; i++){
        if(venda[i].status == 'a'){ // encontrou venda em aberto
            printf("Venda #%d  Total: R$ %.2f\n",
                   venda[i].numVenda, venda[i].totalFinal);
            achou = 1;
        }
    }
 
    if(achou == 0){ // nenhuma venda em aberto encontrada
        printf("Nenhuma venda em aberto!\n");
        return;
    }
 
    printf("\nInforme o numero da venda a pagar (0 para cancelar): ");
    scanf("%d", &num); // le o numero da venda escolhida
 
    if(num == 0) return; // usuario cancelou
 
    // busca a venda pelo numero e processa o pagamento
    for(int i = 0; i < quantidadeVenda; i++){
        if(venda[i].numVenda == num && venda[i].status == 'a'){
            processarPagamento(i); // processa o pagamento da venda encontrada
            return;
        }
    }
 
    printf("Venda nao encontrada ou ja paga.\n");

}

// Retirada do Caixa (Sangria)
/* retirar dinheiro do caixa durante o dia.
   Calcula o total disponivel em dinheiro somando
   a abertura + pagamentos em dinheiro - retirada/sangrias. */
void retiradaCaixa(){
    
    float totalDinheiro; // total de dinheiro disponivel no caixa
    float maxRetirada; // valor maximo que pode ser retirado
    float retirada; // valor que o usuario quer retirar

    if(caixaAberto == 0){ // so permite retirada/sangria com caixa aberto
        printf("O caixa nao esta aberto!\n");
        return;
    }

     printf("\n======== RETIRADA DE CAIXA (SANGRIA) ========\n");
 
    // Soma o dinheiro disponivel: abertura + pagamentos em dinheiro - sangrias anteriores
    totalDinheiro = valorAberturaCaixa - totalretirada;
 
    // soma os pagamentos feitos em dinheiro (tipo 1) ou dinheiro+cartao (tipo 3)
    for(int i = 0; i < quantidadePagamento; i++){
        if(pagamento[i].tipo == 1 || pagamento[i].tipo == 3){
            totalDinheiro += pagamento[i].valorPago;
        }
    }
 
    printf("Total em dinheiro no caixa: R$ %.2f\n", totalDinheiro);
    printf("Deve sobrar pelo menos R$ 50,00 para troco.\n");
 
    maxRetirada = totalDinheiro - 50.0; // calcula o maximo que pode retirar
 
    if(maxRetirada <= 0){ // saldo insuficiente para retirada
        printf("Saldo insuficiente para retirada!\n");
        return;
    }
 
    printf("Valor maximo para retirada: R$ %.2f\n", maxRetirada);
    printf("Informe o valor da retirada: R$ ");
    scanf("%f", &retirada);  // le o valor a ser retirado
  
    if(retirada <= 0 || retirada > maxRetirada){ // valida o valor informado
        printf("ATENCAO: Valor invalido!\n");
        return;
    }
 
    // Acumula na variavel de retirada/sangria
    totalretirada += retirada;
 
    printf("Retirada de R$ %.2f realizada com sucesso!\n", retirada);
    printf("Saldo restante: R$ %.2f\n", totalDinheiro - retirada);

}

// Abrir o Caixa
/* Registra a abertura do caixa com um valor inicial. */
void abrirCaixa(){

    if (caixaAberto == 1) { // caixa ja aberto, nao permite abrir novamente
        printf("\nO caixa ja esta aberto com R$ %.2f!\n", valorAberturaCaixa);
        return;
    }

    printf("\n======== ABERTURA DE CAIXA ========\n");
 
    // repete ate o usuario informar um valor valido (>= 0)
    do {
        printf("Informe o valor da abertura: R$ ");
        scanf("%f", &valorAberturaCaixa); // le o valor de abertura
    
        if (valorAberturaCaixa < 0) // valor negativo e invalido
            printf("Valor invalido! Deve ser maior ou igual a zero.\n");
    } while (valorAberturaCaixa < 0);
 
    caixaAberto = 1; // marca o caixa como aberto
    totalretirada = 0; // zera as retiradas/sangrias ao abrir novo caixa
    printf("Caixa aberto com R$ %.2f!\n", valorAberturaCaixa);

}

// Fechar o Caixa
/* Gera o resumo do dia e valida o fechamento do caixa. */
void fecharCaixa(){

    if (caixaAberto == 0) { // so permite fechar se estiver aberto
        printf("\nO caixa nao esta aberto!\n");
        return;
    }

    printf("\n======== FECHAMENTO DE CAIXA ========\n");
 
    float faturamento = 0; // total das vendas pagas no dia
    float valorPagoD = 0; // dinheiro
    float valorPagoC = 0; // cartao
    float valorPagoDC = 0; // dinheiro + cartao
    int   quantidadeVendaPaga = 0; // quantidade de vendas pagas
    float ajuste, ajusteInformado; // variavel para divergencia  
   
    // soma o faturamento percorrendo as vendas pagas
    for(int i = 0; i < quantidadeVenda; i++){
        if(venda[i].status == 'p'){ // apenas vendas pagas entram no faturamento
            faturamento += venda[i].totalFinal;
            quantidadeVendaPaga++;
        }
    }

    // soma os pagamentos separados por tipo
    for(int i = 0; i < quantidadePagamento; i++){
        if(pagamento[i].tipo == 1){
            valorPagoD  += pagamento[i].valorPago; // dinherio
        }
        if(pagamento[i].tipo == 2){
            valorPagoC  += pagamento[i].valorPago; // cartao
        }
        if(pagamento[i].tipo == 3){
            valorPagoDC += pagamento[i].valorPago; // misto
        }
    }

     // exibe o resumo do fechamento
    printf("Quantidade de vendas realizadas   : %d\n", quantidadeVendaPaga);
    printf("Total do faturamento (Faturamento): R$ %.2f\n", faturamento);
    printf("Valor de abertura de caixa        : R$ %.2f\n", valorAberturaCaixa);
    printf("Total de sangrias                 : R$ %.2f\n", totalretirada);
    printf("Valor pago em dinheiro  (VlPagoD) : R$ %.2f\n", valorPagoD);
    printf("Valor pago em cartao    (VlPagoC) : R$ %.2f\n", valorPagoC);
    printf("Valor pago D+Cartao    (VlPagoDC) : R$ %.2f\n", valorPagoDC);

    // calcula o ajuste: faturamento - soma dos pagamentos (deve ser zero)
    ajuste = faturamento - valorPagoD - valorPagoC - valorPagoDC;

    printf("==================================\n");

    if(ajuste == 0){ // caixa fechou corretamente

        printf("Fechamento de Caixa: OK (zerado corretamente)\n");
        caixaAberto = 0; // fecha o caixa
        valorAberturaCaixa = 0; //zera o valor da abertura
        totalretirada = 0; // zera as retirada/sangrias

    } 
    else{ // ha divergencia de valores

    printf("ATENCAO: O caixa nao podera ser fechado porque ha divergencia de valores\n");

    if(ajuste > 0){ // sobra de dinheiro

        printf("Ajuste necessario: R$ %.2f (sobra de dinheiro)\n", ajuste);

    }
    else{ // falta de dinheiro

        printf("Ajuste necessario: R$ %.2f (falta de dinheiro)\n", ajuste * -1);

    }

    printf("Informe o valor do ajuste para fechar o caixa: R$ ");
    scanf("%f", &ajusteInformado); // le o ajuste informado

    caixaAberto = 0; // fecha o caixa mesmo com ajuste
    valorAberturaCaixa = 0;
    totalretirada = 0;

    printf("Caixa fechado com ajuste de R$ %.2f registrado.\n", ajusteInformado);
}

}

// LISTAGEM DOS CLIENTES
// Exibe todos os clientes cadastrados com todos os seus dados 
void listagemClientes(){

    if (quantidadeCliente == 0) { 
        printf("\nNenhum cliente cadastrado!\n");
        return;
    }

    // percorre o vetor e exibe os dados de cada cliete
    printf("\n======== CLIENTES ========\n");
    for (int i = 0; i < quantidadeCliente; i++)
    {
        printf("\nCodigo:     %d\n", cliente[i].codigo);
        printf("Nome:         %s\n", cliente[i].nomeCompleto);
        printf("Nome Social:  %s\n", cliente[i].nomeSocial);
        printf("CPF:          %s\n", cliente[i].cPF);
        printf("Rua e Numero: %s\n", cliente[i].rua_numero);
        printf("Bairro:       %s\n", cliente[i].bairro);
        printf("Celular:      %s\n", cliente[i].celular);
        printf("=========================\n");

    }

    printf("Total de clientes: %d\n", quantidadeCliente);

}

// LISTAGEM DOS PRODUTOS
//Exibe todos os produtos cadastrados com todos os seus dados
void listagemProdutos(){

    if (quantidadeProduto == 0) {
        printf("\nNenhum produto cadastrado!\n");
        return;
    }

    printf("\n======== PRODUTOS ========\n");
    for (int i = 0; i < quantidadeProduto; i++)
    {
        printf("\nCodigo:         %d\n", produto[i].codigo);
        printf("Produto:        %s\n", produto[i].nomeProduto);
        printf("Categoria:      %s\n", produto[i].categoria);
        printf("Preco Compra: R$%.2f\n", produto[i].precoCompra);
        printf("Margem lucro:   %.2f\n", produto[i].margemLucro);
        printf("Preco Venda:  R$%.2f\n", produto[i].precoVenda);
        printf("Estoque:        %d\n", produto[i].estoque);
        printf("Estoque minimo: %d\n", produto[i].estoqueMinimo);

        //alerta que estoque tá zerado
        if(produto[i].estoque == 0){
            printf("Estoque zerado!\n");
        }
        else if(produto[i].estoque <= produto[i].estoqueMinimo){
            printf("Estoque minimo!\n");
        }
        printf("=========================\n");

    }

    printf("Total de produtos: %d\n", quantidadeProduto);

}

// Listagem das Vendas
// Exibe todas as vendas registradas com seus itens, desconto e total
void listagemVendas(){

    float faturamentoTotal = 0;

if(quantidadeVenda == 0){
        printf("\nNenhuma venda registrada!\n");
        return;
    }
 
    printf("\n======== VENDAS ========\n");
 
    for(int i = 0; i < quantidadeVenda; i++){
 
        if(venda[i].status == 'p'){
            printf("\nVenda #%d  [PAGA]\n", venda[i].numVenda);
        }
        else{
            printf("\nVenda #%d  [ABERTO]\n", venda[i].numVenda);
        }
 
        for(int j = 0; j < venda[i].numItens; j++){
            printf("  %-20s x%d  R$ %.2f\n",
                   venda[i].itens[j].nomeProduto,
                   venda[i].itens[j].quantidade,
                   venda[i].itens[j].totalItem);
        }
 
        if(venda[i].desconto > 0){
            printf("  Desconto: %.2f%%\n", venda[i].desconto);
        }   
 
        printf("  Total: R$ %.2f\n", venda[i].totalFinal);
        printf("=========================\n");
 
        faturamentoTotal += venda[i].totalFinal;
    }
 
    printf("\nFaturamento total: R$ %.2f\n", faturamentoTotal);

}

// Buscar Produtos por codifo
// percorre o vetor de produtos procurando pelo codigo informado. Retorna o indice do produto se encontrado, ou -1 caso nao exista.
int buscarProduto(int codigo){

    for(int i = 0; i < quantidadeProduto; i++){
        if(produto[i].codigo == codigo){ // encontrou o produto
            return i; // retorna o indice
        }
    }
    return -1; // produto nao encontrado

}

// Exibir Produtos
// Exibe a tabela de produtos com codigo, nome, categoria, preco e estoque.
void exibirProduto(){

    printf("\n%-6s %-22s %-15s %10s %8s\n", "Cod", "Produto", "Categoria", "Preco Venda", "Estoque");
    printf("----------------------------------------------------------------\n");
 
    for(int i = 0; i < quantidadeProduto; i++){
        printf("%-6d %-22s %-15s R$ %7.2f %8d\n",
               produto[i].codigo,
               produto[i].nomeProduto,
               produto[i].categoria,
               produto[i].precoVenda,
               produto[i].estoque);
    }
 
    printf("----------------------------------------------------------------\n");

}

// Salvando a informação
/* Salva todas as info em arquivo de texto (.dat) pra que na proxima vez que rodar o programa já tenha as info. 
Salva: clientes, produtos, vendas (com itens), pagamentos */
void salvarInformacao(){

    FILE *f; // ponteiro para arquivo

    // ===== CLIENTES =====
    f = fopen("clientes.dat", "w"); // abre o arquivo para escrita
    if(f != NULL){
        fprintf(f, "%d\n", quantidadeCliente);  // salva a quantidade primeiro
        for(int i = 0; i < quantidadeCliente; i++){
            fprintf(f, "%d\n",  cliente[i].codigo);
            fprintf(f, "%s\n",  cliente[i].nomeCompleto);
            fprintf(f, "%s\n",  cliente[i].nomeSocial);
            fprintf(f, "%s\n",  cliente[i].cPF);
            fprintf(f, "%s\n",  cliente[i].rua_numero);
            fprintf(f, "%s\n",  cliente[i].bairro);
            fprintf(f, "%s\n",  cliente[i].celular);
        }
        fclose(f); // fecha o arquivo
    }

    // ===== PRODUTOS =====
    f = fopen("produtos.dat", "w");
    if(f != NULL){
        fprintf(f, "%d\n", quantidadeProduto);
        for(int i = 0; i < quantidadeProduto; i++){
            fprintf(f, "%d\n",   produto[i].codigo);
            fprintf(f, "%s\n",   produto[i].nomeProduto);
            fprintf(f, "%s\n",   produto[i].categoria);
            fprintf(f, "%.2f\n", produto[i].precoCompra);
            fprintf(f, "%.2f\n", produto[i].margemLucro);
            fprintf(f, "%.2f\n", produto[i].precoVenda);
            fprintf(f, "%d\n",   produto[i].estoque);
            fprintf(f, "%d\n",   produto[i].estoqueMinimo);
        }
        fclose(f);
    }

    // ===== VENDAS =====
    f = fopen("vendas.dat", "w");
    if(f != NULL){
        fprintf(f, "%d\n", quantidadeVenda);
        for(int i = 0; i < quantidadeVenda; i++){
            fprintf(f, "%d\n",   venda[i].numVenda);
            fprintf(f, "%d\n",   venda[i].numItens);
            fprintf(f, "%.2f\n", venda[i].totalCarrinho);
            fprintf(f, "%.2f\n", venda[i].desconto);
            fprintf(f, "%.2f\n", venda[i].totalFinal);
            fprintf(f, "%c\n",   venda[i].status);
            // salva os itens de cada venda
            for(int j = 0; j < venda[i].numItens; j++){
                fprintf(f, "%d\n",   venda[i].itens[j].codigoProduto);
                fprintf(f, "%s\n",   venda[i].itens[j].nomeProduto);
                fprintf(f, "%.2f\n", venda[i].itens[j].precoVenda);
                fprintf(f, "%d\n",   venda[i].itens[j].quantidade);
                fprintf(f, "%.2f\n", venda[i].itens[j].totalItem);
            }
        }
        fclose(f);
    }

    // ===== PAGAMENTOS =====
    f = fopen("pagamentos.dat", "w");
    if(f != NULL){
        fprintf(f, "%d\n", quantidadePagamento);
        for(int i = 0; i < quantidadePagamento; i++){
            fprintf(f, "%d\n",   pagamento[i].numVenda);
            fprintf(f, "%.2f\n", pagamento[i].valorPago);
            fprintf(f, "%d\n",   pagamento[i].tipo);
        }
        fclose(f); 
    }

    printf("Dados salvos com sucesso!\n");

}

// Carregando Informação já salva
/* Le os dados salvos anteriormente dos arquivos.
Carrega: clientes, produtos, vendas (com itens), pagamentos. Se o arquivo nao existir, nao faz nada */
void carregarInformacao(){

    FILE *f;

    // ===== CLIENTES =====
    f = fopen("clientes.dat", "r"); // abre para leitura
    if(f != NULL){
        fscanf(f, "%d", &quantidadeCliente); // le a quantidade salva
        cliente = malloc(quantidadeCliente * sizeof(Clientes)); // aloca memoria
        for(int i = 0; i < quantidadeCliente; i++){
            fscanf(f, "%d",       &cliente[i].codigo);
            fscanf(f, " %[^\n]",  cliente[i].nomeCompleto);
            fscanf(f, " %[^\n]",  cliente[i].nomeSocial);
            fscanf(f, " %[^\n]",  cliente[i].cPF);
            fscanf(f, " %[^\n]",  cliente[i].rua_numero);
            fscanf(f, " %[^\n]",  cliente[i].bairro);
            fscanf(f, " %[^\n]",  cliente[i].celular);
        }
        fclose(f);
    }

    // ===== PRODUTOS =====
    f = fopen("produtos.dat", "r");
    if(f != NULL){
        fscanf(f, "%d", &quantidadeProduto);
        produto = malloc(quantidadeProduto * sizeof(Produtos));
        for(int i = 0; i < quantidadeProduto; i++){
            fscanf(f, "%d",      &produto[i].codigo);
            fscanf(f, " %[^\n]", produto[i].nomeProduto);
            fscanf(f, " %[^\n]", produto[i].categoria);
            fscanf(f, "%f",      &produto[i].precoCompra);
            fscanf(f, "%f",      &produto[i].margemLucro);
            fscanf(f, "%f",      &produto[i].precoVenda);
            fscanf(f, "%d",      &produto[i].estoque);
            fscanf(f, "%d",      &produto[i].estoqueMinimo);
        }
        fclose(f);
    }

    // ===== VENDAS =====
    f = fopen("vendas.dat", "r");
    if(f != NULL){
        fscanf(f, "%d", &quantidadeVenda);
        venda = malloc(quantidadeVenda * sizeof(Venda));
        for(int i = 0; i < quantidadeVenda; i++){
            fscanf(f, "%d",  &venda[i].numVenda);
            fscanf(f, "%d",  &venda[i].numItens);
            fscanf(f, "%f",  &venda[i].totalCarrinho);
            fscanf(f, "%f",  &venda[i].desconto);
            fscanf(f, "%f",  &venda[i].totalFinal);
            fscanf(f, " %c", &venda[i].status);
            // carrega os itens de cada venda
            for(int j = 0; j < venda[i].numItens; j++){
                fscanf(f, "%d",      &venda[i].itens[j].codigoProduto);
                fscanf(f, " %[^\n]", venda[i].itens[j].nomeProduto);
                fscanf(f, "%f",      &venda[i].itens[j].precoVenda);
                fscanf(f, "%d",      &venda[i].itens[j].quantidade);
                fscanf(f, "%f",      &venda[i].itens[j].totalItem);
            }
        }
        fclose(f);
    }

    // ===== PAGAMENTOS =====
    f = fopen("pagamentos.dat", "r");
    if(f != NULL){
        fscanf(f, "%d", &quantidadePagamento);
        pagamento = malloc(quantidadePagamento * sizeof(Pagamento));
        for(int i = 0; i < quantidadePagamento; i++){
            fscanf(f, "%d", &pagamento[i].numVenda);
            fscanf(f, "%f", &pagamento[i].valorPago);
            fscanf(f, "%d", &pagamento[i].tipo);
        }
        fclose(f);
    }

}

#include <stdio.h>
#include <stdlib.h>

/* ========Structs======== */
//Clientes
typedef struct Clientes{
    int codigo;
    char nomeCompleto[80];
    char nomeSocial[80];
    char cPF[15];
    char rua_numero[100];
    char bairro[50];
    char celular[20];
}Clientes;

//Produtos
typedef struct Produtos{
    int codigo;
    char nomeProduto[80], categoria[30];
    float precoCompra;
    float margemLucro;
    float precoVenda;
    int estoque, estoqueMinimo;
}Produtos;

// Item Venda
typedef struct ItemVenda{
    int codigoProduto;
    char nomeProduto[80];
    float precoVenda;
    int quantidade;
    float totalItem;
}ItemVenda;

// Venda
typedef struct Venda{
    int numVenda;
    //Vetor da struct ItemVenda. 
    ItemVenda itens[50]; /* Cada venda armazena seus proprios produtos comprados.Cada posicao do vetor representa um item da venda. */
    int numItens;
    float totalCarrinho;
    float desconto;
    float totalFinal;
    char status; // 'a' = aberto, 'p' = pago
}Venda;

//Pagamento
typedef struct Pagamento{
    int numVenda;
    float valorPago;
    int tipo;   // 1 = dinheiro, 2 = cartao, 3 = dinheiro+cartao 
}Pagamento;

//variavel global
Clientes *cliente = NULL;
Produtos *produto = NULL;
Venda *venda = NULL;
Pagamento *pagamento = NULL;

int quantidadeCliente = 0;
int quantidadeProduto = 0;
int quantidadeVenda = 0;
int quantidadePagamento = 0;

float valorAberturaCaixa = 0;
float totalretirada = 0;
int caixaAberto = 0;


/* ========Prototipo das Funções======== */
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
    
    carregarInformacao();

    menuPrincipal();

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
        scanf("%d", &opMenuPrincipal);

        switch (opMenuPrincipal)
        {
        case 1:
            menuCadastro();
            break;
        case 2:
            menuVendas();
            break;
        case 3:
            abrirCaixa();
            break;
        case 4:
            fecharCaixa();
            break;
        case 5:
            menuRelatorios();
            break;
        case 6:
            printf("Saindo...\n");
            break;
        
        default:
            printf("Opcao invalida!\n");
            break;
        }

    } while (opMenuPrincipal != 6);

    //Pergunta se quer salvar as coisas antes de sair
    printf("Deseja salvar as informcao (clientes, produtos, vendas e pagamentos)? \n");
    printf("1 - Sim 2 - Nao\n");
    scanf("%d", &save);

    if(save == 1){
        salvarInformacao();
    }

    printf("Fim de expediente...\n");
    
}

// Menu de Cadastro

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
            cadastroCliente();
            break;
        case 2:
            cadastroProduto();
            break;
        case 3:
            break;
        default:
            printf("Opcao invalida!\n");
            break;
        }
    }while(opCadastro != 3);
}

// Menu de VEndas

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
            novaVenda();
            break;
        case 2:
            retiradaCaixa();
            break;
        case 3:
            pagarVendaAberta();
            break;
        case 4:
            break;
        default:
            printf("Opcao invalida!\n");
            break;
        }
    } while (opVenda != 4);
    


}

// Menu de Relatorios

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
            listagemClientes();
            break;
        case 2:
            listagemProdutos();
            break;
        case 3:
            listagemVendas();
            break;
        case 4:
            break;
        default:
        printf("Opcao invalida!\n");
            break;
        }

    } while (opRelatorio != 4);
    

}

// CADASTRO DOS CLIENTES

void cadastroCliente(){

    if(quantidadeCliente == 0){
        cliente = malloc(sizeof(Clientes));
    }
    else{
        cliente = realloc(cliente, (quantidadeCliente + 1) * (sizeof(Clientes)));
    }

    if(cliente == NULL){
        printf("Erro de alocacao de memoria!\n");
        return;
    }

    cliente[quantidadeCliente].codigo = quantidadeCliente + 1;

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

    quantidadeCliente++;
        
    printf("Cliente %d cadastrado com sucesso!\n", quantidadeCliente);

}

// CADASTRO DOS PRODUTOS

void cadastroProduto(){

    if(quantidadeProduto == 0){
        produto = malloc(sizeof(Produtos));
    }
    else{
        produto = realloc(produto, (quantidadeProduto + 1) * (sizeof(Produtos)));
    }

    if(produto == NULL){
        printf("Erro de alocacao de memoria!\n");
        return;
    }

    produto[quantidadeProduto].codigo = quantidadeProduto + 1000;

    printf("Nome do Produto: ");
    scanf(" %[^\n]", produto[quantidadeProduto].nomeProduto);

    printf("Categoria (Alimento, Material de Limpeza, Padaria): ");
    scanf(" %[^\n]", produto[quantidadeProduto].categoria);

    printf("Preco de Compra: ");
    scanf("%f", &produto[quantidadeProduto].precoCompra);

    printf("Margem de Lucro (porcentagem): ");
    scanf("%f", &produto[quantidadeProduto].margemLucro);

    produto[quantidadeProduto].precoVenda = (produto[quantidadeProduto].precoCompra + (produto[quantidadeProduto].precoCompra * produto[quantidadeProduto].margemLucro) / 100);

    printf("Quantidade em estoque: ");
    scanf("%d", &produto[quantidadeProduto].estoque);

    printf("Estoque minimo: ");
    scanf("%d", &produto[quantidadeProduto].estoqueMinimo);

    quantidadeProduto++;

    printf("Produto %d cadastrado com sucesso!\n", quantidadeProduto);

}

// Nova Venda

void novaVenda(){

    char continuar = 's';
    int cod;
    int idx;
    int qtd;
    int pos;


    if(caixaAberto == 0){
        printf("\nATENCAO: Abra o caixa antes de fazer vendas!\n");
        return;
    }

    if(quantidadeProduto == 0){
        printf("\nNenhum produto cadastrado!\n");
        return;
    }

    if(quantidadeVenda == 0){
        venda = malloc(sizeof(Venda));
    }
    else{
        venda = realloc(venda, (quantidadeVenda + 1) * sizeof(Venda));
    }

    if(venda == NULL){
        printf("Erro de alocacao de memoria!\n");
        return;
    }

    venda[quantidadeVenda].numVenda      = quantidadeVenda + 1;
    venda[quantidadeVenda].numItens      = 0;
    venda[quantidadeVenda].totalCarrinho = 0;
    venda[quantidadeVenda].desconto      = 0;
    venda[quantidadeVenda].totalFinal    = 0;
    venda[quantidadeVenda].status        = 'a';

 
    while(continuar == 's' || continuar == 'S'){
 
        printf("\n======== NOVA VENDA #%d ========\n", venda[quantidadeVenda].numVenda);
        exibirProduto();
 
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
        scanf("%d", &cod);
 
        idx = buscarProduto(cod);
 
        if(idx == -1){
            printf("Produto nao encontrado!\n");
            continue;
        }
 
        // Regra 3: nao permite vender com estoque zerado
        if(produto[idx].estoque == 0){
            printf("ATENCAO: Produto '%s' com estoque ZERADO. Venda nao permitida!\n",
                   produto[idx].nomeProduto);
            continue;
        }
 
        printf("Informe a quantidade: ");
        scanf("%d", &qtd);
 
        // Regra 2: quantidade maior que o estoque
        if(qtd > produto[idx].estoque){
            printf("ATENCAO: Voce deseja vender %d produto(s). Ha somente %d em estoque! Continuar? (s/n): ",
                   qtd, produto[idx].estoque);
            char resp;
            scanf(" %c", &resp);
            if(resp != 's' && resp != 'S') continue;
            qtd = produto[idx].estoque;
        }
 
        // Adiciona o item no carrinho
        pos = venda[quantidadeVenda].numItens;
 
        venda[quantidadeVenda].itens[pos].codigoProduto = produto[idx].codigo;
        venda[quantidadeVenda].itens[pos].precoVenda    = produto[idx].precoVenda;
        venda[quantidadeVenda].itens[pos].quantidade    = qtd;
        venda[quantidadeVenda].itens[pos].totalItem     = produto[idx].precoVenda * qtd;
 
        // Copia o nome do produto para o item
        int k = 0;
        while(produto[idx].nomeProduto[k] != '\0' && k < 79){
            venda[quantidadeVenda].itens[pos].nomeProduto[k] = produto[idx].nomeProduto[k];
            k++;
        }
        venda[quantidadeVenda].itens[pos].nomeProduto[k] = '\0';
 
        venda[quantidadeVenda].totalCarrinho += venda[quantidadeVenda].itens[pos].totalItem;
        venda[quantidadeVenda].numItens++;
 
        // Baixa o estoque
        produto[idx].estoque -= qtd;
 
        // Regra 1: alerta estoque minimo
        if(produto[idx].estoque <= produto[idx].estoqueMinimo)
            printf("[!] ALERTA: Estoque de '%s' atingiu o minimo! (%d restantes)\n",
                   produto[idx].nomeProduto, produto[idx].estoque);
 
        printf("Novo item no carrinho? (s/n): ");
        scanf(" %c", &continuar);
    }
 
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
 
    printf("Ha desconto? Informe 0 (nao) ou o percentual concedido: ");
    scanf("%f", &venda[quantidadeVenda].desconto);
 
    if(venda[quantidadeVenda].desconto > 0){
        venda[quantidadeVenda].totalFinal =
            venda[quantidadeVenda].totalCarrinho *
            (1.0 - venda[quantidadeVenda].desconto / 100.0);
    }
    else{
        venda[quantidadeVenda].totalFinal = venda[quantidadeVenda].totalCarrinho;
    }
 
    printf("Total final: R$ %.2f\n", venda[quantidadeVenda].totalFinal);
 
    quantidadeVenda++;
 
    processarPagamento(quantidadeVenda - 1);
    
}

// Processar Pagamento

void processarPagamento(int indiceVenda){

    printf("\n======== PAGAMENTO ========\n");
    printf("Venda #%d  Total: R$ %.2f\n",
           venda[indiceVenda].numVenda,
           venda[indiceVenda].totalFinal);
    printf("1 - Pagamento em dinheiro\n");
    printf("2 - Pagamento no cartao\n");
    printf("3 - Pagamento dinheiro + cartao\n");
    printf("4 - Voltar (venda fica em aberto)\n");
    printf("Opcao: ");
 
    int opcao;
    scanf("%d", &opcao);
 
    if(opcao == 4){
        printf("Venda ficara em aberto.\n");
        return;
    }
 
    if(quantidadePagamento == 0){
        pagamento = malloc(sizeof(Pagamento));
    }
    else{
        pagamento = realloc(pagamento, (quantidadePagamento + 1) * sizeof(Pagamento));
    }
 
    if(pagamento == NULL){
        printf("Erro de alocacao de memoria!\n");
        return;
    }
 
    pagamento[quantidadePagamento].numVenda  = venda[indiceVenda].numVenda;
    pagamento[quantidadePagamento].valorPago = venda[indiceVenda].totalFinal;
    pagamento[quantidadePagamento].tipo      = opcao;
 
    if(opcao == 1){
 
        // Dinheiro
        printf("Valor recebido: R$ ");
        float recebido;
        scanf("%f", &recebido);
 
        if(recebido < venda[indiceVenda].totalFinal){
            printf("Valor insuficiente! Venda ficara em aberto.\n");
            return;
        }
 
        printf("Troco: R$ %.2f\n", recebido - venda[indiceVenda].totalFinal);
 
    }
    else if(opcao == 2){
 
        // Cartao
        printf("Confirme na maquininha (1 = OK / 0 = Falhou): ");
        int conf;
        scanf("%d", &conf);
 
        if(conf != 1){
            printf("Pagamento no cartao falhou. Venda em aberto.\n");
            return;
        }
 
    }
    else if(opcao == 3){
 
        // Dinheiro + Cartao
        printf("Valor em dinheiro: R$ ");
        float emDinheiro;
        scanf("%f", &emDinheiro);
 
        float restante = venda[indiceVenda].totalFinal - emDinheiro;
        printf("Valor restante no cartao: R$ %.2f\n", restante);
        printf("Confirme o cartao (1 = OK / 0 = Falhou): ");
        int conf;
        scanf("%d", &conf);
 
        if(conf != 1){
            printf("Pagamento no cartao falhou. Venda em aberto.\n");
            return;
        }
 
    }
    else{
        printf("Opcao invalida!\n");
        return;
    }
 
    venda[indiceVenda].status = 'p';
    quantidadePagamento++;
    printf("Pagamento registrado com sucesso!\n");

}

// Pagar Vendas em Aberto

void pagarVendaAberta(){

    printf("\n======== VENDAS EM ABERTO ========\n");
 
    int achou = 0;
 
    for(int i = 0; i < quantidadeVenda; i++){
        if(venda[i].status == 'a'){
            printf("Venda #%d  Total: R$ %.2f\n",
                   venda[i].numVenda, venda[i].totalFinal);
            achou = 1;
        }
    }
 
    if(!achou){
        printf("Nenhuma venda em aberto!\n");
        return;
    }
 
    printf("\nInforme o numero da venda a pagar (0 para cancelar): ");
    int num;
    scanf("%d", &num);
 
    if(num == 0) return;
 
    for(int i = 0; i < quantidadeVenda; i++){
        if(venda[i].numVenda == num && venda[i].status == 'a'){
            processarPagamento(i);
            return;
        }
    }
 
    printf("Venda nao encontrada ou ja paga.\n");

}

// Retirada do Caixa (Sangria)

void retiradaCaixa(){
    
    float totalDinheiro;
    float maxRetirada;
    float retirada;

    if(caixaAberto == 0){
        printf("O caixa nao esta aberto!\n");
        return;
    }

     printf("\n======== RETIRADA DE CAIXA (SANGRIA) ========\n");
 
    // Soma o dinheiro disponivel: abertura + pagamentos em dinheiro - sangrias anteriores
    totalDinheiro = valorAberturaCaixa - totalretirada;
 
    for(int i = 0; i < quantidadePagamento; i++){
        if(pagamento[i].tipo == 1 || pagamento[i].tipo == 3){
            totalDinheiro += pagamento[i].valorPago;
        }
    }
 
    printf("Total em dinheiro no caixa: R$ %.2f\n", totalDinheiro);
    printf("Deve sobrar pelo menos R$ 50,00 para troco.\n");
 
    maxRetirada = totalDinheiro - 50.0;
 
    if(maxRetirada <= 0){
        printf("Saldo insuficiente para retirada!\n");
        return;
    }
 
    printf("Valor maximo para retirada: R$ %.2f\n", maxRetirada);
    printf("Informe o valor da retirada: R$ ");
    scanf("%f", &retirada);
 
    if(retirada <= 0 || retirada > maxRetirada){
        printf("ATENCAO: Valor invalido!\n");
        return;
    }
 
    // Acumula na variavel de sangria
    totalretirada += retirada;
 
    printf("Retirada de R$ %.2f realizada com sucesso!\n", retirada);
    printf("Saldo restante: R$ %.2f\n", totalDinheiro - retirada);

}

// Abrir o Caixa

void abrirCaixa(){

    if (caixaAberto == 1) {
        printf("\nO caixa ja esta aberto com R$ %.2f!\n", valorAberturaCaixa);
        return;
    }

    printf("\n======== ABERTURA DE CAIXA ========\n");
 
    do {
        printf("Informe o valor da abertura: R$ ");
        scanf("%f", &valorAberturaCaixa);
    
        if (valorAberturaCaixa < 0)
            printf("Valor invalido! Deve ser maior ou igual a zero.\n");
    } while (valorAberturaCaixa < 0);
 
    caixaAberto = 1;
    totalretirada = 0;
    printf("Caixa aberto com R$ %.2f!\n", valorAberturaCaixa);

}

// Fechar o Caixa
void fecharCaixa(){

    if (caixaAberto == 0) {
        printf("\nO caixa nao esta aberto!\n");
        return;
    }

    printf("\n======== FECHAMENTO DE CAIXA ========\n");
 
    float faturamento = 0;
    float valorPagoD = 0; // dinheiro
    float valorPagoC = 0; // cartao
    float valorPagoDC = 0; // dinheiro + cartao
    int   quantidadeVendaPaga = 0;
    float ajuste, ajusteInformado;   
    
    for(int i = 0; i < quantidadeVenda; i++){
        if(venda[i].status == 'p'){
            faturamento += venda[i].totalFinal;
            quantidadeVendaPaga++;
        }
    }

    for(int i = 0; i < quantidadePagamento; i++){
        if(pagamento[i].tipo == 1){
            valorPagoD  += pagamento[i].valorPago;
        }
        if(pagamento[i].tipo == 2){
            valorPagoC  += pagamento[i].valorPago;
        }
        if(pagamento[i].tipo == 3){
            valorPagoDC += pagamento[i].valorPago;
        }
    }

    printf("Quantidade de vendas realizadas   : %d\n", quantidadeVendaPaga);
    printf("Total do faturamento (Faturamento): R$ %.2f\n", faturamento);
    printf("Valor de abertura de caixa        : R$ %.2f\n", valorAberturaCaixa);
    printf("Total de sangrias                 : R$ %.2f\n", totalretirada);
    printf("Valor pago em dinheiro  (VlPagoD) : R$ %.2f\n", valorPagoD);
    printf("Valor pago em cartao    (VlPagoC) : R$ %.2f\n", valorPagoC);
    printf("Valor pago D+Cartao    (VlPagoDC) : R$ %.2f\n", valorPagoDC);

    ajuste = faturamento - valorPagoD - valorPagoC - valorPagoDC;

    printf("==================================\n");

    if(ajuste == 0){

        printf("Fechamento de Caixa: OK (zerado corretamente)\n");
        caixaAberto = 0;
        valorAberturaCaixa = 0;
        totalretirada = 0;

    }
    else{

    printf("ATENCAO: O caixa nao podera ser fechado porque ha divergencia de valores\n");

    if(ajuste > 0){

        printf("Ajuste necessario: R$ %.2f (sobra de dinheiro)\n", ajuste);

    }
    else{

        printf("Ajuste necessario: R$ %.2f (falta de dinheiro)\n", ajuste * -1);

    }

    printf("Informe o valor do ajuste para fechar o caixa: R$ ");
    scanf("%f", &ajusteInformado);

    caixaAberto = 0;
    valorAberturaCaixa = 0;
    totalretirada = 0;

    printf("Caixa fechado com ajuste de R$ %.2f registrado.\n", ajusteInformado);
}

}

// LISTAGEM DOS CLIENTES

void listagemClientes(){

    if (quantidadeCliente == 0) {
        printf("\nNenhum cliente cadastrado!\n");
        return;
    }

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
// Retorna o indice do produto no vetor, ou -1 se nao encontrar
int buscarProduto(int codigo){

    for(int i = 0; i < quantidadeProduto; i++){
        if(produto[i].codigo == codigo)
            return i;
    }
    return -1;

}

// Exibir Produtos
void exibirProduto(){

    printf("\n%-6s %-22s %-15s %10s %8s\n",
           "Cod", "Produto", "Categoria", "Preco Venda", "Estoque");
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
void salvarInformacao(){

    FILE *f;

    // ===== CLIENTES =====
    f = fopen("clientes.dat", "w");
    if(f != NULL){
        fprintf(f, "%d\n", quantidadeCliente);
        for(int i = 0; i < quantidadeCliente; i++){
            fprintf(f, "%d\n",  cliente[i].codigo);
            fprintf(f, "%s\n",  cliente[i].nomeCompleto);
            fprintf(f, "%s\n",  cliente[i].nomeSocial);
            fprintf(f, "%s\n",  cliente[i].cPF);
            fprintf(f, "%s\n",  cliente[i].rua_numero);
            fprintf(f, "%s\n",  cliente[i].bairro);
            fprintf(f, "%s\n",  cliente[i].celular);
        }
        fclose(f);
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

    // ===== CAIXA =====
    f = fopen("caixa.dat", "w");
    if(f != NULL){
        fprintf(f, "%d\n",   caixaAberto);
        fprintf(f, "%.2f\n", valorAberturaCaixa);
        fprintf(f, "%.2f\n", totalretirada);
        fclose(f);
    }

    printf("Dados salvos com sucesso!\n");

}

// Carregando Informação já salva
void carregarInformacao(){

    FILE *f;

    // ===== CLIENTES =====
    f = fopen("clientes.dat", "r");
    if(f != NULL){
        fscanf(f, "%d", &quantidadeCliente);
        cliente = malloc(quantidadeCliente * sizeof(Clientes));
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

    // ===== CAIXA =====
    f = fopen("caixa.dat", "r");
    if(f != NULL){
        fscanf(f, "%d", &caixaAberto);
        fscanf(f, "%f", &valorAberturaCaixa);
        fscanf(f, "%f", &totalretirada);
        fclose(f);
    }

}
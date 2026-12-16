#include "RPN.hpp"

/* ========================================================================== */
/*                        FORMA CANÓNICA ORTODOXA                             */
/* ========================================================================== */

/* Construtor por omissão: inicializa a pilha vazia */
RPN::RPN(void)
{
}

/* Construtor de cópia: delega a cópia ao operador de atribuição */
RPN::RPN(const RPN &other)
{
	*this = other;
}

/* Operador de atribuição: protege contra auto-atribuição e copia a pilha */
RPN &RPN::operator=(const RPN &other)
{
	if (this != &other)
		this->_stack = other._stack;
	return (*this);
}

/* Destrutor: a std::stack (e a std::list interna) libertam a memória sozinhas */
RPN::~RPN(void)
{
}

/* ========================================================================== */
/*                  PASSO 1: IDENTIFICAÇÃO E CÁLCULO DE OPERADORES            */
/* ========================================================================== */

/* Verifica se o token corresponde a uma das quatro operações suportadas */
bool	RPN::_isOperator(char c) const
{
	return (c == '+' || c == '-' || c == '*' || c == '/');
}

/*
** Executa uma operação aritmética sobre os dois números do topo da pilha:
** 1. Exige pelo menos 2 operandos na pilha (caso contrário, expressão inválida).
** 2. ATENÇÃO À ORDEM LIFO:
**    - O primeiro pop() extrai o operando da DIREITA (right).
**    - O segundo pop() extrai o operando da ESQUERDA (left).
**    Exemplo: em "8 2 /", o 2 está no topo (right) e o 8 por baixo (left),
**    resultando em 8 / 2 = 4 (e não 2 / 8).
** 3. Protege contra divisão por zero antes de efetuar '/'.
*/
void	RPN::_applyOperator(char op)
{
	if (this->_stack.size() < 2)
		throw std::runtime_error("Error");

	long	right = this->_stack.top();
	this->_stack.pop();
	long	left = this->_stack.top();
	this->_stack.pop();

	if (op == '+')
		this->_stack.push(left + right);
	else if (op == '-')
		this->_stack.push(left - right);
	else if (op == '*')
		this->_stack.push(left * right);
	else if (op == '/')
	{
		if (right == 0)
			throw std::runtime_error("Error");
		this->_stack.push(left / right);
	}
}

/* ========================================================================== */
/*               PASSO 2: LEITURA DOS TOKENS E AVALIAÇÃO DA EXPRESSÃO         */
/* ========================================================================== */

/*
** Percorre a expressão passada em argv[1] token a token:
** - Limpa a pilha no início para permitir reutilizar o mesmo objeto RPN.
** - Usa std::istringstream para ignorar espaços e isolar cada elemento.
** - Garante que todos os tokens têm comprimento 1 (dígitos '0'-'9' ou operadores),
**   rejeitando números >= 10, negativos na entrada, parênteses ou letras.
** - No final, a pilha tem de conter exatamente 1 elemento (o resultado final).
*/
long	RPN::evaluate(const std::string &expression)
{
	std::istringstream	iss(expression);
	std::string			token;

	/* Garante que a pilha começa limpa antes de avaliar uma nova expressão */
	while (!this->_stack.empty())
		this->_stack.pop();

	/* Extrai cada palavra/token separado por espaços em branco */
	while (iss >> token)
	{
		/* Como os números vão de 0 a 9 e os operadores têm 1 char, length != 1 é erro */
		if (token.length() != 1)
			throw std::runtime_error("Error");

		char	c = token[0];
		if (std::isdigit(static_cast<unsigned char>(c)))
			this->_stack.push(c - '0');
		else if (this->_isOperator(c))
			this->_applyOperator(c);
		else
			throw std::runtime_error("Error");
	}

	/*
	** Validação final:
	** - Se size() == 0: a string estava vazia ou só tinha espaços.
	** - Se size() > 1:  faltaram operadores para consumir os números (ex.: "1 2 3 +").
	*/
	if (this->_stack.size() != 1)
		throw std::runtime_error("Error");

	return (this->_stack.top());
}

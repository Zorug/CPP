#ifndef RPN_HPP
# define RPN_HPP

# include <iostream>
# include <sstream>
# include <string>
# include <stack>
# include <list>
# include <cctype>
# include <stdexcept>

/*
** Classe RPN (C++98 - Forma Canónica Ortodoxa)
**
** Responsável por:
** 1. Receber uma expressão matemática em Notação Polaca Inversa (pós-fixa),
**    onde os operadores surgem depois dos operandos (ex.: "7 7 * 7 -").
** 2. Processar cada token através de uma pilha LIFO (Last In, First Out),
**    garantindo que os números de entrada são dígitos únicos (0 a 9) e que
**    os operadores são apenas '+', '-', '*' ou '/'.
** 3. Utilizar std::list<long> como contentor subjacente da std::stack,
**    poupando std::vector e std::deque para o ex02.
*/
class RPN
{
	private:
		/*
		** Pilha LIFO que armazena os operandos e resultados intermédios.
		** - Usamos 'long' em vez de 'int' para evitar overflow em cadeias longas
		**   de multiplicações.
		** - O espaço em '> >' é obrigatório no padrão C++98 para não ser
		**   interpretado como o operador de bitshift '>>'.
		*/
		std::stack<long, std::list<long> >	_stack;

		/*
		** Métodos auxiliares privados:
		** - _isOperator:    verifica se o caractere é '+', '-', '*' ou '/'.
		** - _applyOperator: retira os dois elementos do topo da pilha, executa
		**                   a operação na ordem correta e volta a empilhar.
		*/
		bool	_isOperator(char c) const;
		void	_applyOperator(char op);

	public:
		/* Forma Canónica Ortodoxa (obrigatória nos módulos C++ 02 a 09) */
		RPN(void);
		RPN(const RPN &other);
		RPN &operator=(const RPN &other);
		~RPN(void);

		/* Avalia a expressão RPN completa e devolve o resultado final */
		long	evaluate(const std::string &expression);
};

#endif

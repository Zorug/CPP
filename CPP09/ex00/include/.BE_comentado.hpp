#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <iostream>
# include <fstream>
# include <string>
# include <map>
# include <cstdlib>
# include <cctype>
# include <stdexcept>

/*
** Classe BitcoinExchange (C++98 - Forma Canónica Ortodoxa)
**
** Responsável por:
** 1. Carregar e armazenar o histórico de cotações (data.csv) num std::map,
**    mantendo as datas ordenadas cronologicamente para pesquisas em O(log n).
** 2. Ler um ficheiro de transações (ex.: input.txt), validar o formato de cada
**    linha ("YYYY-MM-DD | valor"), verificar limites de calendário e intervalos
**    numéricos [0, 1000], e calcular o valor convertido usando a cotação da
**    data exata ou da data anterior mais próxima.
*/
class BitcoinExchange
{
	private:
		/*
		** Contentor associativo que guarda pares (Chave = Data, Valor = Taxa).
		** Como a data segue o formato ISO "YYYY-MM-DD", a ordenação alfabética
		** das std::string corresponde exatamente à ordem cronológica.
		*/
		std::map<std::string, double>	_rates;

		/*
		** Métodos auxiliares privados para encapsular cada etapa do algoritmo:
		** - _loadDatabase: lê o CSV e preenche o mapa _rates.
		** - _isValidDate:  valida sintaxe "YYYY-MM-DD" e dias reais do calendário.
		** - _isValidValue: valida e converte a string numérica para double de forma segura.
		** - _processLine:  interpreta uma linha do ficheiro de entrada e imprime o resultado.
		*/
		void	_loadDatabase(const std::string &filename);
		bool	_isValidDate(const std::string &date) const;
		bool	_isValidValue(const std::string &valStr, double &value) const;
		void	_processLine(const std::string &line) const;

	public:
		/* Forma Canónica Ortodoxa (obrigatória nos módulos C++ 02 a 09) */
		BitcoinExchange(void);
		BitcoinExchange(const BitcoinExchange &other);
		BitcoinExchange &operator=(const BitcoinExchange &other);
		~BitcoinExchange(void);

		/* Ponto de entrada público para processar o ficheiro passado em argv[1] */
		void	processInputFile(const std::string &filename) const;
};

#endif
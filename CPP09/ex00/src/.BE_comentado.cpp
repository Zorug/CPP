#include "BitcoinExchange.hpp"

/* ========================================================================== */
/*                        FORMA CANÓNICA ORTODOXA                             */
/* ========================================================================== */

/*
** Construtor por omissão:
** Assim que o objeto BitcoinExchange é instanciado, carrega automaticamente
** a base de dados histórica "data.csv" para a memória (_rates).
*/
BitcoinExchange::BitcoinExchange(void)
{
	this->_loadDatabase("data.csv");
}

/* Construtor de cópia: delega a cópia dos atributos ao operador de atribuição */
BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
{
	*this = other;
}

/* Operador de atribuição: evita auto-atribuição e copia o std::map interno */
BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		this->_rates = other._rates;
	return (*this);
}

/* Destrutor: o std::map liberta automaticamente a sua árvore interna ao sair de escopo */
BitcoinExchange::~BitcoinExchange(void)
{
}

/* ========================================================================== */
/*                     PASSO 1: CARREGAR A BASE DE DADOS                      */
/* ========================================================================== */

/*
** Lê o ficheiro CSV ("date,exchange_rate") linha a linha e insere cada par
** na árvore rubro-negra do std::map (_rates).
*/
void	BitcoinExchange::_loadDatabase(const std::string &filename)
{
	/* Em C++98, std::ifstream exige const char* (por isso usamos .c_str()) */
	std::ifstream	file(filename.c_str());
	std::string		line;

	if (!file.is_open())
		throw std::runtime_error("Error: could not open file.");

	while (std::getline(file, line))
	{
		/* Ignora linhas vazias e o cabeçalho inicial do CSV */
		if (line.empty() || line == "date,exchange_rate")
			continue ;

		/* Procura a vírgula que separa a data da taxa de câmbio */
		size_t	commaPos = line.find(',');
		if (commaPos == std::string::npos)
			continue ;

		std::string	date = line.substr(0, commaPos);
		std::string	rateStr = line.substr(commaPos + 1);

		/* Converte a taxa para double usando std::strtod (compatível com C++98) */
		char	*endPtr = NULL;
		double	rate = std::strtod(rateStr.c_str(), &endPtr);

		/* Garante que houve conversão válida e não há lixo no fim da linha */
		if (endPtr != rateStr.c_str() && (*endPtr == '\0' || *endPtr == '\r'))
			this->_rates[date] = rate;
	}

	/* Se nenhuma entrada válida foi carregada, aborta a execução */
	if (this->_rates.empty())
		throw std::runtime_error("Error: database is empty or invalid.");
}

/* ========================================================================== */
/*                 PASSO 2: LER E PROCESSAR O FICHEIRO INPUT                  */
/* ========================================================================== */

/*
** Abre o ficheiro passado pelo utilizador (argv[1]), ignora o cabeçalho
** "date | value" na primeira linha (se existir) e encaminha cada linha
** para validação e cálculo.
*/
void	BitcoinExchange::processInputFile(const std::string &filename) const
{
	std::ifstream	file(filename.c_str());
	std::string		line;
	bool			firstLine = true;

	if (!file.is_open())
	{
		std::cerr << "Error: could not open file." << std::endl;
		return ;
	}

	while (std::getline(file, line))
	{
		/* Remove eventual '\r' (carriage return) caso o ficheiro tenha formato CRLF */
		if (!line.empty() && line[line.size() - 1] == '\r')
			line.erase(line.size() - 1);

		if (line.empty())
			continue ;

		/* Ignora o cabeçalho apenas se aparecer na primeira linha não vazia */
		if (firstLine && line == "date | value")
		{
			firstLine = false;
			continue ;
		}
		firstLine = false;

		this->_processLine(line);
	}
}

/* ========================================================================== */
/*                   PASSO 3: VALIDAÇÃO DE DATA E DE VALOR                    */
/* ========================================================================== */

/*
** Verifica se a data cumpre estritamente o formato "YYYY-MM-DD" e se
** corresponde a um dia real do calendário (incluindo anos bissextos).
*/
bool	BitcoinExchange::_isValidDate(const std::string &date) const
{
	/* Comprimento exato de 10 caracteres e hífenes nas posições 4 e 7 */
	if (date.length() != 10 || date[4] != '-' || date[7] != '-')
		return (false);

	/* Todos os restantes caracteres têm de ser dígitos numéricos */
	for (size_t i = 0; i < date.length(); ++i)
	{
		if (i == 4 || i == 7)
			continue ;
		if (!std::isdigit(static_cast<unsigned char>(date[i])))
			return (false);
	}

	/* Extrai ano, mês e dia */
	int	year = std::atoi(date.substr(0, 4).c_str());
	int	month = std::atoi(date.substr(5, 2).c_str());
	int	day = std::atoi(date.substr(8, 2).c_str());

	if (month < 1 || month > 12 || day < 1)
		return (false);

	/* Tabela de dias por mês; ajusta fevereiro para 29 em anos bissextos */
	int	daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
		daysInMonth[1] = 29;

	return (day <= daysInMonth[month - 1]);
}

/*
** Valida a sintaxe do número antes de o converter para double:
** - Bloqueia espaços iniciais, múltiplos pontos decimais ou caracteres inválidos
**   (como "nan", "inf" ou "12a") que std::strtod aceitaria sozinho.
** - Usa double para evitar overflow com valores acima de INT_MAX (ex.: 2147483648).
*/
bool	BitcoinExchange::_isValidValue(const std::string &valStr, double &value) const
{
	if (valStr.empty() || std::isspace(static_cast<unsigned char>(valStr[0])))
		return (false);

	bool	hasDot = false;
	bool	hasDigit = false;

	for (size_t i = 0; i < valStr.length(); ++i)
	{
		if (i == 0 && (valStr[i] == '+' || valStr[i] == '-'))
			continue ;
		if (valStr[i] == '.')
		{
			if (hasDot)
				return (false);
			hasDot = true;
		}
		else if (std::isdigit(static_cast<unsigned char>(valStr[i])))
			hasDigit = true;
		else
			return (false);
	}

	if (!hasDigit)
		return (false);

	char	*endPtr = NULL;
	value = std::strtod(valStr.c_str(), &endPtr);
	return (*endPtr == '\0');
}

/* ========================================================================== */
/*             PASSO 4: PESQUISA NA ÁRVORE (UPPER_BOUND) E CÁLCULO            */
/* ========================================================================== */

/*
** Analisa uma linha no formato "YYYY-MM-DD | valor", aplica todas as regras
** de validação pela ordem esperada no enunciado e consulta o std::map.
*/
void	BitcoinExchange::_processLine(const std::string &line) const
{
	/* 1. Verifica a existência do separador exato " | " */
	size_t	pipePos = line.find(" | ");
	if (pipePos == std::string::npos)
	{
		std::cerr << "Error: bad input => " << line << std::endl;
		return ;
	}

	std::string	date = line.substr(0, pipePos);
	std::string	valStr = line.substr(pipePos + 3);
	double		value = 0.0;

	/* 2. Valida o formato da data e a sintaxe numérica do valor */
	if (!this->_isValidDate(date) || !this->_isValidValue(valStr, value))
	{
		std::cerr << "Error: bad input => " << line << std::endl;
		return ;
	}

	/* 3. Valida o intervalo permitido pelo enunciado: [0, 1000] */
	if (value < 0)
	{
		std::cerr << "Error: not a positive number." << std::endl;
		return ;
	}
	if (value > 1000)
	{
		std::cerr << "Error: too large a number." << std::endl;
		return ;
	}

	/*
	** 4. Pesquisa na árvore do std::map:
	** upper_bound(date) devolve o primeiro nó com chave estritamente > date.
	** - Se it == _rates.begin(), a data pedida é anterior ao primeiro registo
	**   da base de dados (2009-01-02), logo não existe cotação anterior.
	** - Caso contrário, recuamos uma posição (--it) para obter exatamente a
	**   data pedida (se existir) ou a data imediatamente anterior mais próxima.
	*/
	std::map<std::string, double>::const_iterator	it = this->_rates.upper_bound(date);
	if (it == this->_rates.begin())
	{
		std::cerr << "Error: bad input => " << line << std::endl;
		return ;
	}
	--it;

	/* 5. Multiplica a quantidade pela taxa encontrada (it->second) e imprime */
	std::cout << date << " => " << value << " = " << (value * it->second) << std::endl;
}
#pragma once

#include <parse/parse.h>
#include <parse/syntax.h>

#include <parse/default/instance.h>
#include <parse/default/symbol.h>
#include <parse/default/number.h>

namespace parse_choy {

template <typename expression>
struct type_name_t : parse::syntax {
	string mod;
	string name;
	vector<expression> params;

	type_name_t() {
		debug_name = "choy_typename";
	}

	type_name_t(tokenizer &tokens, std::any data={}) {
		debug_name = "choy_typename";
		parse(tokens, data);
	}

	~type_name_t() {
	}

	void parse(tokenizer &tokens, std::any data={}) {
		tokens.syntax_start(this);

		tokens.increment(false);
		tokens.expect("[");

		tokens.increment(false);
		tokens.expect(".");

		tokens.increment(true);
		tokens.expect<parse::instance>();

		if (tokens.decrement(__FILE__, __LINE__)) {
			name = tokens.next();
		}

		if (tokens.decrement(__FILE__, __LINE__)) {
			tokens.next();

			if (tokens.decrement(__FILE__, __LINE__)) {
				mod = name;
				name = tokens.next();
			}
		}

		if (tokens.decrement(__FILE__, __LINE__)) {
			tokens.increment(true);
			tokens.expect("]");

			tokens.increment(true);
			tokens.expect<expression>(data);
			if (tokens.decrement(__FILE__, __LINE__)) {
				params.push_back(expression(tokens, data));

				tokens.increment(false);
				tokens.expect(",");

				while (tokens.decrement(__FILE__, __LINE__)) {
					tokens.next();

					tokens.increment(true);
					tokens.expect<expression>(data);

					if (tokens.decrement(__FILE__, __LINE__)) {
						params.push_back(expression(tokens, data));
					}

					tokens.increment(false);
					tokens.expect(",");
				}
			}

			if (tokens.decrement(__FILE__, __LINE__)) {
				tokens.next();
			}
		}

		tokens.syntax_end(this);
	}

	static bool is_next(tokenizer &tokens, int i, std::any data={}) {
		return tokens.is_next<parse::instance>(i);
	}

	static void register_syntax(tokenizer &tokens) {
		if (!tokens.syntax_registered<type_name_t<expression> >()) {
			tokens.register_syntax<type_name_t<expression> >();
			tokens.register_token<parse::symbol>();
			tokens.register_token<parse::instance>();
		}
	}

	string to_string(string tab) const {
		string result = (mod.empty() ? std::string("") : (mod + ".")) + name;
		if (not params.empty()) {
			result += "[";
			for (size_t i = 0; i < params.size(); i++) {
				if (i != 0) {
					result += ",";
				}
				result += params[i].to_string(tab);
			}
			result += "]";
		}
		return result;
	}

	parse::syntax *clone() const {
		return new type_name_t<expression>(*this);
	}

};

}

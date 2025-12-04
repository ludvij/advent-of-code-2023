#ifndef LUD_PARSER_HEADER
#define LUD_PARSER_HEADER
#include <charconv>
#include <string_view>
#include <vector>
#include "lud_core.hpp"
#include <array>

namespace Lud {

template<NumberType N> N parse_num(const std::string_view& sv);


std::vector<std::string_view> split(const std::string_view& src, const std::string_view& delim);
template<size_t N> std::array<std::string_view, N> split(const std::string_view& src, const std::string_view& delim);

}







namespace Lud {

namespace detail {

inline std::vector<int> kmp_table(const std::string_view& W)
{
	int pos = 1;
	// current candidate substring
	int cnd = 0;
	std::vector<int> T(W.length());
	T[0] = -1;
	while(static_cast<size_t>(pos) < W.length()) {
		if (W[pos] == W[cnd]) {
			T[pos] = T[cnd];
		}
		else {
			T[pos] = cnd;
			while(cnd >= 0 && W[pos] != W[cnd]) {
				cnd = T[cnd];
			}
		}
		pos++;
		cnd++;
	}

	return T;
}

inline std::vector<int> do_kmp(const std::string_view& S, const std::string_view& W)
{
	std::vector<int> found;
	int j = 0;
	int k = 0;
	const auto T = detail::kmp_table(W);
	while (static_cast<size_t>(j) < S.length()) {
		if (S[j] == W[k]) {
			j++;
			k++;
			if (static_cast<size_t>(k) == W.size()) {
				found.push_back(j - k);
				k = T[k - 1];
			}
		}
		else {
			k = T[k];
			if (k < 0) {
				j++;
				k++;
			}
		} 
	}

	return found;
}

}

template<NumberType N> N parse_num(const std::string_view& sv)
{
	N val = 0;
	std::from_chars(sv.data(), sv.data() + sv.size(), val);
	return val;
}

inline std::vector<std::string_view> split(const std::string_view& src, const std::string_view& delim)
{
	const auto indexes = detail::do_kmp(src, delim);
	std::vector<std::string_view> parts;
	if (indexes.empty()) {
		parts.push_back(src);
	} 
	else {
		parts.push_back(src.substr(0, indexes[0]));

		for(size_t i = 1; i < indexes.size(); i++) {
			int size = indexes[i] - indexes[i - 1] - delim.size();
			parts.push_back(src.substr(indexes[i - 1] + delim.size(), size));
		}

		parts.push_back(src.substr(indexes.back() + delim.size()));
	}

	return parts;
}

template<size_t N> std::array<std::string_view, N> split(const std::string_view& src, const std::string_view& delim)
{
	const auto indexes = detail::do_kmp(src, delim);
	std::array<std::string_view, N> parts;
	if (indexes.empty()) {
		parts[0] = src;
	} 
	else {
		size_t part = 0;
		parts[part++] = src.substr(0, indexes[0]);

		if (N > 2) {
			for(size_t i = 1; i < indexes.size(); i++) {
				int size = indexes[i] - indexes[i - 1] - delim.size();
				parts[part++] = src.substr(indexes[i - 1] + delim.size(), size);
			}
		}
		if (N > 1) {
			parts[part++] = src.substr(indexes.back() + delim.size());
		}
	}

	return parts;
}


}
#endif
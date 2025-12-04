// Aoc 2023 Day 12 Part 1
// author: Lud
#include "lud_parser.hpp"
#include <algorithm>
#include <lud_utils.hpp>
#include <vector>


s64 count_cfgs(const std::string unk, const std::vector<size_t> info)
{
	if (unk.empty()) {
		return info.size() == 0 ? 1 : 0;
	}
	if (info.empty()) {
		return std::ranges::find(unk, '#') != unk.end() ? 0 : 1;
	}
	s64 result = 0;

	if (unk[0] == '?' || unk[0] == '.') {
		result += count_cfgs(unk.substr(1), info);
	}
	if (unk[0] == '#' || unk[0] == '?') {
		if (info[0] <= unk.size()) {
			const auto block = unk.substr(0, info[0]);
			if (std::ranges::find(block, '.') == block.end())
			if (info[0] == unk.size() || unk[info[0]] != '#') {
				const std::vector<size_t> sub_vec(info.begin() + 1, info.end());
				result += count_cfgs(unk.substr((info[0] + 1 ) % unk.size()), sub_vec);
			}
		}
	}

	return result;
}

s64 do_operation(const char* filename)
{
	auto lines = Lud::Slurper::Slurp(filename);
	s64 res = 0;
	for(const auto& line: lines) {
		const auto parts = Lud::split(line, " ");
		const auto info_parts = Lud::split(parts[1], ",");
		
		std::vector<size_t> info;
		for(const auto& i: info_parts) {
			info.push_back(Lud::parse_num<size_t>(i));
		}
		res += count_cfgs(std::string(parts[0]), info);
	}
	return res;
}


int main(int argc, char** argv)
{
	if (argc < 2) {
		std::cout << "Usage: " << argv[0] << " path/to/file\n";
		return 0;
	}
	const auto res = do_operation(argv[1]);
	NO_PRINT(
		Lud::assert_eq(do_operation("test.txt"), 21);
	);
	std::cout << "Total " << res << '\n';
	return 0;
}

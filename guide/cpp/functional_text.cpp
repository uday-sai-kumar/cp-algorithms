#include <iomanip>
#include <iostream>
#include <locale>
#include <regex>
#include <sstream>
#include <string>
#include <version>

#if defined(__cpp_lib_format) && __cpp_lib_format >= 201907L
#include <format>
#endif

int main() {
    const std::string text = "id=oak score=27";
    const std::regex field(R"(id=([a-z]+) score=([0-9]+))");
    std::smatch match;
    const bool valid = std::regex_match(text, match, field);
    std::cout << "valid=" << (valid ? "yes" : "no") << '\n';
    if (valid) {
        std::cout << "id=" << match[1].str() << '\n';
        std::cout << "score=" << match[2].str() << '\n';
    }
    std::cout << "censored=" << std::regex_replace(text, std::regex("[0-9]"), "#") << '\n';
    const double rate = 0.375;
#if defined(__cpp_lib_format) && __cpp_lib_format >= 201907L
    std::cout << std::format("rate={:.3f}\n", rate);
#else
    std::ostringstream rendered;
    rendered.imbue(std::locale::classic());
    rendered << std::fixed << std::setprecision(3) << rate;
    std::cout << "rate=" << rendered.str() << '\n';
#endif
}

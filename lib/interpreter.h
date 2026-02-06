#include "lexer.h"
#include "parser.h"
#include "nodes.h"
#include "token_rules.h"

void inline AddStandardLibrary(Scope& scope) {
    // abs(x) – абсолютное значение
    std::shared_ptr<FunctionValue> abs_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                double x = std::any_cast<double>(args[0]);
                return std::abs(x);
            },
            1
        );
    scope["abs"] = abs_ptr;

    // ceil(x) – округление вверх
    std::shared_ptr<FunctionValue> ceil_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                double x = std::any_cast<double>(args[0]);
                return std::ceil(x);
            },
            1
        );
    scope["ceil"] = ceil_ptr;

    // floor(x) – округление вниз
    std::shared_ptr<FunctionValue> floor_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                double x = std::any_cast<double>(args[0]);
                return std::floor(x);
            },
            1
        );
    scope["floor"] = floor_ptr;

    // round(x) – округление до ближайшего целого
    std::shared_ptr<FunctionValue> round_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                double x = std::any_cast<double>(args[0]);
                return std::round(x);
            },
            1
        );
    scope["round"] = round_ptr;

    // sqrt(x) – квадратный корень
    std::shared_ptr<FunctionValue> sqrt_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                double x = std::any_cast<double>(args[0]);
                return std::sqrt(x);
            },
            1
        );
    scope["sqrt"] = sqrt_ptr;

    // rnd(n) – случайное целое от 0 до n-1
    std::shared_ptr<FunctionValue> rnd_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                int n = static_cast<int>(std::any_cast<double>(args[0]));
                if (n <= 0) return 0.0;
                return static_cast<double>(std::rand() % n);
            },
            1
        );
    scope["rnd"] = rnd_ptr;

    // parse_num(s) – преобразует строку в число, иначе nil
    std::shared_ptr<FunctionValue> parse_num_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                const std::any& v = args[0];
                if (v.type() != typeid(std::string)) {
                    return std::any{}; // nil
                }
                const std::string& s = std::any_cast<std::string>(v);
                try {
                    size_t idx = 0;
                    double x = std::stod(s, &idx);
                    if (idx == s.size()) {
                        return x;
                    }
                    return std::any{}; // nil
                } catch (...) {
                    return std::any{}; // nil
                }
            },
            1
        );
    scope["parse_num"] = parse_num_ptr;

    // to_string(n) – преобразует число в строку
    std::shared_ptr<FunctionValue> to_string_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                double x = std::any_cast<double>(args[0]);
                std::string s = std::to_string(x);
                // Убираем лишние нули и точку, если нужно
                if (s.find('.') != std::string::npos) {
                    while (!s.empty() && s.back() == '0') s.pop_back();
                    if (!s.empty() && s.back() == '.') s.pop_back();
                }
                return s;
            },
            1
        );
    scope["to_string"] = to_string_ptr;

    //
    // --- Функции для работы со строками ---
    //

    // len(s) – длина строки
    std::shared_ptr<FunctionValue> len_str_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                const std::any& v = args[0];
                if (v.type() == typeid(std::string)) {
                    return static_cast<double>(std::any_cast<std::string>(v).size());
                } else {
                    throw std::runtime_error("len() expects a string or list");
                }
            },
            1
        );
    scope["len"] = len_str_ptr;

    // lower(s) – в нижний регистр
    std::shared_ptr<FunctionValue> lower_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                const std::string& s = std::any_cast<std::string>(args[0]);
                std::string out = s;
                for (char& c : out) {
                    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
                }
                return out;
            },
            1
        );
    scope["lower"] = lower_ptr;

    // upper(s) – в верхний регистр
    std::shared_ptr<FunctionValue> upper_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                const std::string& s = std::any_cast<std::string>(args[0]);
                std::string out = s;
                for (char& c : out) {
                    c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
                }
                return out;
            },
            1
        );
    scope["upper"] = upper_ptr;

    // split(s, delim) – разделение строки
    std::shared_ptr<FunctionValue> split_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                const std::string& s     = std::any_cast<std::string>(args[0]);
                const std::string& delim = std::any_cast<std::string>(args[1]);
                std::vector<std::any> result;
                if (delim.empty()) {
                    // Если разделитель пустой, возвращаем каждый символ
                    for (char c : s) {
                        result.push_back(std::string(1, c));
                    }
                    return result;
                }
                size_t start = 0;
                while (true) {
                    size_t pos = s.find(delim, start);
                    if (pos == std::string::npos) {
                        result.push_back(s.substr(start));
                        break;
                    }
                    result.push_back(s.substr(start, pos - start));
                    start = pos + delim.size();
                }
                return result;
            },
            2
        );
    scope["split"] = split_ptr;

    // join(list, delim) – объединение списка в строку
    std::shared_ptr<FunctionValue> join_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                const std::vector<std::any>& lst   = std::any_cast<std::vector<std::any>>(args[0]);
                const std::string&         delim = std::any_cast<std::string>(args[1]);
                std::string out;
                for (size_t i = 0; i < lst.size(); ++i) {
                    const std::any& elem = lst[i];
                    if (elem.type() == typeid(std::string)) {
                        out += std::any_cast<std::string>(elem);
                    } else if (elem.type() == typeid(double)) {
                        std::string s = std::to_string(std::any_cast<double>(elem));
                        // Обрезаем лишние нули
                        if (s.find('.') != std::string::npos) {
                            while (!s.empty() && s.back() == '0') s.pop_back();
                            if (!s.empty() && s.back() == '.') s.pop_back();
                        }
                        out += s;
                    } else {
                        throw std::runtime_error("join() expects list of strings or numbers");
                    }
                    if (i + 1 < lst.size()) {
                        out += delim;
                    }
                }
                return out;
            },
            2
        );
    scope["join"] = join_ptr;

    // replace(s, old, new) – замена подстроки
    std::shared_ptr<FunctionValue> replace_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                std::string s       = std::any_cast<std::string>(args[0]);
                const std::string& old_sub = std::any_cast<std::string>(args[1]);
                const std::string& new_sub = std::any_cast<std::string>(args[2]);
                if (old_sub.empty()) {
                    return s;
                }
                size_t pos = 0;
                while ((pos = s.find(old_sub, pos)) != std::string::npos) {
                    s.replace(pos, old_sub.size(), new_sub);
                    pos += new_sub.size();
                }
                return s;
            },
            3
        );
    scope["replace"] = replace_ptr;

    //
    // --- Функции для работы со списками ---
    //

    // range(x, y, step) – возвращает список чисел [x; y) с шагом step
    std::shared_ptr<FunctionValue> range_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                double x    = std::any_cast<double>(args[0]);
                double y    = std::any_cast<double>(args[1]);
                double step = 1.0;
                if (args.size() == 3) {
                    step = std::any_cast<double>(args[2]);
                }
                std::vector<std::any> result;
                if (step == 0) {
                    return result;
                }
                if (step > 0) {
                    for (double v = x; v < y; v += step) {
                        result.push_back(v);
                    }
                } else {
                    for (double v = x; v > y; v += step) {
                        result.push_back(v);
                    }
                }
                return result;
            },
            /*ожидает от 2 до 3 аргументов: будем считать, что третий необязательный*/
            3
        );
    scope["range"] = range_ptr;

    // len(list) – длина списка (функция len уже перекрывает строку и список)
    // (ниже не требуется переопределять, т.к. мы уже добавили len выше)

    // push(list, x) – вернуть новый список с добавленным элементом в конец
    std::shared_ptr<FunctionValue> push_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                std::vector<std::any> lst = std::any_cast<std::vector<std::any>>(args[0]);
                lst.push_back(args[1]);
                return lst;
            },
            2
        );
    scope["push"] = push_ptr;

    // pop(list) – удалить и вернуть последний элемент (возвращаем элемент; исходный список не меняется)
    std::shared_ptr<FunctionValue> pop_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                std::vector<std::any> lst = std::any_cast<std::vector<std::any>>(args[0]);
                if (lst.empty()) {
                    return std::any{}; // nil
                }
                std::any last = lst.back();
                lst.pop_back();
                return last;
            },
            1
        );
    scope["pop"] = pop_ptr;

    // insert(list, index, x) – вернуть новый список с вставленным элементом
    std::shared_ptr<FunctionValue> insert_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                std::vector<std::any> lst = std::any_cast<std::vector<std::any>>(args[0]);
                int index = static_cast<int>(std::any_cast<double>(args[1]));
                if (index < 0) {
                    index = static_cast<int>(lst.size()) + index;
                }
                if (index < 0) index = 0;
                if (index > static_cast<int>(lst.size())) index = static_cast<int>(lst.size());
                lst.insert(lst.begin() + index, args[2]);
                return lst;
            },
            3
        );
    scope["insert"] = insert_ptr;

    // remove(list, index) – вернуть новый список без элемента по индексу
    std::shared_ptr<FunctionValue> remove_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                std::vector<std::any> lst = std::any_cast<std::vector<std::any>>(args[0]);
                int index = static_cast<int>(std::any_cast<double>(args[1]));
                if (index < 0) {
                    index = static_cast<int>(lst.size()) + index;
                }
                if (index < 0 || index >= static_cast<int>(lst.size())) {
                    return lst; // ничего не делаем, возвращаем исходный
                }
                lst.erase(lst.begin() + index);
                return lst;
            },
            2
        );
    scope["remove"] = remove_ptr;

    // sort(list) – вернуть новый отсортированный список.
    // Поведение при разных типах – implementation-defined.
    std::shared_ptr<FunctionValue> sort_ptr =
        std::make_shared<NativeFunctionValue>(
            [](const std::vector<std::any>& args) -> std::any {
                std::vector<std::any> lst = std::any_cast<std::vector<std::any>>(args[0]);
                // Попробуем сортировать только числами и строками отдельно:
                std::vector<double>   nums;
                std::vector<std::string> strs;
                for (const auto& e : lst) {
                    if (e.type() == typeid(double)) {
                        nums.push_back(std::any_cast<double>(e));
                    } else if (e.type() == typeid(std::string)) {
                        strs.push_back(std::any_cast<std::string>(e));
                    } else {
                        // Игнорируем прочие типы
                    }
                }
                std::sort(nums.begin(), nums.end());
                std::sort(strs.begin(), strs.end());
                std::vector<std::any> result;
                for (double x : nums) {
                    result.push_back(x);
                }
                for (const auto& s : strs) {
                    result.push_back(s);
                }
                return result;
            },
            1
        );
    scope["sort"] = sort_ptr;
}


bool inline interpret(std::istream& input, std::ostream& output) {
    try {
        Lexer lexer(input);
        auto tokens = lexer.MakeTokens();
        Parser parser(tokens);
        auto ast = parser.ParseCode();
        Scope scope;
        AddStandardLibrary(scope);
        ast->evaluate(scope, output);

        return true;
    }
    catch (const std::exception&) {
        return false;
    }
}





-- calculator
-- Разбор выражения с помощью рекурсивного спуска
local function evaluate(expr)
    local pos = 1
    local len = #expr

    -- Пропустить пробелы
    local function skip()
        while pos <= len and expr:sub(pos, pos):match("%s") do
            pos = pos + 1
        end
    end

    -- Разобрать число
    local function parse_number()
        skip()
        local start = pos
        while pos <= len and expr:sub(pos, pos):match("[%d%.]") do
            pos = pos + 1
        end
        local s = expr:sub(start, pos - 1)
        return tonumber(s)
    end

    -- expression := term (('+' | '-') term)*
    local function parse_expression()
        local left = parse_term()
        while true do
            skip()
            local c = expr:sub(pos, pos)
            if c == "+" then
                pos = pos + 1
                left = left + parse_term()
            elseif c == "-" then
                pos = pos + 1
                left = left - parse_term()
            else
                break
            end
        end
        return left
    end

    -- term := factor (('*' | '/') factor)*
    local function parse_term()
        local left = parse_factor()
        while true do
            skip()
            local c = expr:sub(pos, pos)
            if c == "*" then
                pos = pos + 1
                left = left * parse_factor()
            elseif c == "/" then
                pos = pos + 1
                local right = parse_factor()
                if right == 0 then
                    error("деление на ноль")
                end
                left = left / right
            else
                break
            end
        end
        return left
    end

    -- factor := number | '(' expression ')' | '-' factor
    local function parse_factor()
        skip()
        local c = expr:sub(pos, pos)
        if c == "(" then
            pos = pos + 1
            local val = parse_expression()
            skip()
            if expr:sub(pos, pos) ~= ")" then
                error("ожидалась закрывающая скобка")
            end
            pos = pos + 1
            return val
        elseif c == "-" then
            pos = pos + 1
            return -parse_factor()
        else
            return parse_number()
        end
    end

    local result = parse_expression()
    skip()
    if pos <= len then
        error("неожиданный символ: " .. expr:sub(pos, pos))
    end
    return result
end

-- Основной цикл
while true do
    io.write("Введите пример (или 'quit' для выхода): ")
    io.flush()
    local line = io.read()
    if line == nil or line == "quit" then
        break
    end

    if line:match("%S") then  -- не пустая строка
        local ok, result = pcall(evaluate, line)
        if ok then
            -- Красивый вывод: целые без .0
            if result == math.floor(result) then
                print(string.format("= %d", result))
            else
                print(string.format("= %g", result))
            end
        else
            print("Ошибка: " .. tostring(result))
        end
    end
end

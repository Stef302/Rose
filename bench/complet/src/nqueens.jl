function bench_nqueens()
    function solve_nqueens(n)
        function is_safe(board, row, col)
            for r in 1:row-1
                c = board[r]
                if c == col || abs(c - col) == row - r
                    return false
                end
            end
            return true
        end
        function place(board, row)
            if row > n
                return true
            end
            for col in 1:n
                if is_safe(board, row, col)
                    board[row] = col
                    if place(board, row + 1)
                        return true
                    end
                    board[row] = 0
                end
            end
            return false
        end
        board = zeros(Int, n)
        d = time_ns()
        if place(board, 1)
            f = time_ns()
            println("RESULT:1")
            println("INTERNAL_NS:$(f - d)")
        else
            f = time_ns()
            println("RESULT:0")
            println("INTERNAL_NS:$(f - d)")
        end
    end
    solve_nqueens(8)
end
bench_nqueens()
function bench_binary_search()
    n = 100000
    arr = collect(0:n-1)
    target = n ÷ 2
    d = time_ns()
    function binary_search(arr, target)
        lo, hi = 1, length(arr)
        while lo <= hi
            mid = (lo + hi) ÷ 2
            if arr[mid] == target
                return mid
            elseif arr[mid] < target
                lo = mid + 1
            else
                hi = mid - 1
            end
        end
        return -1
    end
    result = binary_search(arr, target)
    f = time_ns()
    println("RESULT:$result")
    println("INTERNAL_NS:$(f - d)")
end
bench_binary_search()
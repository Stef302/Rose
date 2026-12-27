function bench_merge_sort()
    function merge_sort(arr)
        if length(arr) <= 1
            return arr
        end
        mid = length(arr) ÷ 2
        left = merge_sort(arr[1:mid])
        right = merge_sort(arr[length(arr)-mid+1:end])
        result = Int[]
        i = j = 1
        while i <= length(left) && j <= length(right)
            if left[i] <= right[j]
                push!(result, left[i])
                i += 1
            else
                push!(result, right[j])
                j += 1
            end
        end
        append!(result, left[i:end])
        append!(result, right[j:end])
        return result
    end
    n = 10000
    arr = rand(n)
    d = time_ns()
    sorted = merge_sort(arr)
    f = time_ns()
    println("RESULT:sorted")
    println("INTERNAL_NS:$(f - d)")
end
bench_merge_sort()
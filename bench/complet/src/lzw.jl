function bench_lzw()
    function lzw_compress(data)
        dict = Dict{UInt8,Int}()
        for i in 1:256
            dict[UInt8(i)] = i
        end
        w = UInt8(data[1])
        k = 256
        result = Int[]
        for c in data[2:end]
            wc = w * 256 + c
            if haskey(dict, wc)
                w = dict[wc]
            else
                push!(result, dict[w])
                dict[wc] = k
                k += 1
                w = c
            end
        end
        if w != 0
            push!(result, dict[w])
        end
        return result
    end
    data = UInt8("TOBEORNOTTOBEORTOBEORNOT")
    d = time_ns()
    compressed = lzw_compress(data)
    f = time_ns()
    println("RESULT:compressed")
    println("INTERNAL_NS:$(f - d)")
end
bench_lzw()
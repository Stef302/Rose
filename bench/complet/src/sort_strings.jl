function bench_sort_strings()
    words = ["hello", "world", "algorithm", "sort", "benchmark", "julia", "languages", "testing", "example", "data"]
    d = time_ns()
    sorted = sort(words)
    f = time_ns()
    println("RESULT:length(sorted)")
    println("INTERNAL_NS:$(f - d)")
end
bench_sort_strings()
function bench_regex()
    text = "hello world hello julia"
    d = time_ns()
    count = length(matchall(r"hello", text))
    f = time_ns()
    println("RESULT:$count")
    println("INTERNAL_NS:$(f - d)")
end
bench_regex()
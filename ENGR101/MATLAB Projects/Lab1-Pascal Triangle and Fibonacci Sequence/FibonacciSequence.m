function A = FibonacciSequence(n)
A = [0 1];
for i = 3:n+1
    A(i) = A(i-2) + A(i-1);
end
A = A(2:end);
end
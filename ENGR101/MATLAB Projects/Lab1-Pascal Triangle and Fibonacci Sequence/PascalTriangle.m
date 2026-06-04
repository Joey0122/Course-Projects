function B = PascalTriangle(n)
B = zeros(n,2*n+1);
B(1, n+1) = 1;
for i = 2:n
    for j = 2:n*2
        x = B(i-1,j-1);
        y = B(i-1,j+1);
        B(i,j) = x + y;
    end
end
B(:,[1,2*n+1]) = [];
end
 function A = Relation(n)
 C = pascal(n);
 A = ones(1,n);
 for i = 1:n
     m = ceil(i/2);%这一串数字的个数
     fn = 0;
     for j = 1:m
         hang = i-(2*(j-1));
         lie = j;
         dfn = C(hang,lie);
         fn = fn + dfn;
     end
     A(i) = fn;
 end
 end

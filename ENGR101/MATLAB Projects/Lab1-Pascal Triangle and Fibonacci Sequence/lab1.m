row = input('');
B = PascalTriangle(row);
B(B == 0) = B(B == 0)-1;
strB = mat2str(B);
strC = strrep(strB,'-1',' ');
strY = strrep(strC,';','\n');
strJ = strrep(strY,'[','');
strP = strrep(strJ,']','');
YJP = insertAfter(strP,1,'\n');
fprintf(YJP)
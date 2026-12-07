set terminal pngcairo size 1000,700 enhanced font 'Arial,11'
set xlabel "Tamaño del diccionario (n)"
set ylabel "Tiempo medio de búsqueda (s)"
set grid
set key top left box opaque

f_lin(x)  = a1*x + b1
f_bin(x)  = a2*log(x) + b2
f_auto(x) = a3*x + b3

# 1. UNIFORME - ORDENADO
set output "1_uniforme_ordenado.png"
set title "Generador Uniforme - Diccionarios Ordenados"
a1 = 1e-9; b1 = 0; fit f_lin(x)  "< awk -F'[:| ]+' '{print $2, $6}' unif_ord_lin.dat"  via a1, b1
a2 = 1e-9; b2 = 0; fit f_bin(x)  "< awk -F'[:| ]+' '{print $2, $6}' unif_ord_bin.dat"  via a2, b2
a3 = 1e-9; b3 = 0; fit f_auto(x) "< awk -F'[:| ]+' '{print $2, $6}' unif_ord_auto.dat" via a3, b3

plot "< awk -F'[:| ]+' '{print $2, $6}' unif_ord_lin.dat"  with points pt 7 lc rgb "#d95f02" title "Lineal", \
     f_lin(x)  with lines lw 2 lc rgb "#d95f02" title "Ajuste Lineal", \
     "< awk -F'[:| ]+' '{print $2, $6}' unif_ord_bin.dat"  with points pt 5 lc rgb "#1b9e77" title "Binaria", \
     f_bin(x)  with lines lw 2 lc rgb "#1b9e77" title "Ajuste Binaria", \
     "< awk -F'[:| ]+' '{print $2, $6}' unif_ord_auto.dat" with points pt 9 lc rgb "#7570b3" title "Autoorganizada", \
     f_auto(x) with lines lw 2 dt 2 lc rgb "#7570b3" title "Ajuste Autoorg."

# 2. UNIFORME - NO ORDENADO
set output "2_uniforme_no_ordenado.png"
set title "Generador Uniforme - Diccionarios No Ordenados"
a1 = 1e-9; b1 = 0; fit f_lin(x)  "< awk -F'[:| ]+' '{print $2, $6}' unif_des_lin.dat"  via a1, b1
a3 = 1e-9; b3 = 0; fit f_auto(x) "< awk -F'[:| ]+' '{print $2, $6}' unif_des_auto.dat" via a3, b3

plot "< awk -F'[:| ]+' '{print $2, $6}' unif_des_lin.dat"  with points pt 7 lc rgb "#d95f02" title "Lineal", \
     f_lin(x)  with lines lw 2 lc rgb "#d95f02" title "Ajuste Lineal", \
     "< awk -F'[:| ]+' '{print $2, $6}' unif_des_auto.dat" with points pt 9 lc rgb "#7570b3" title "Autoorganizada", \
     f_auto(x) with lines lw 2 dt 2 lc rgb "#7570b3" title "Ajuste Autoorg."

# 3. POTENCIAL - ORDENADO
set output "3_potencial_ordenado.png"
set title "Generador Potencial - Diccionarios Ordenados"
a1 = 1e-9; b1 = 0; fit f_lin(x)  "< awk -F'[:| ]+' '{print $2, $6}' pot_ord_lin.dat"  via a1, b1
a2 = 1e-9; b2 = 0; fit f_bin(x)  "< awk -F'[:| ]+' '{print $2, $6}' pot_ord_bin.dat"  via a2, b2
a3 = 1e-9; b3 = 0; fit f_auto(x) "< awk -F'[:| ]+' '{print $2, $6}' pot_ord_auto.dat" via a3, b3

plot "< awk -F'[:| ]+' '{print $2, $6}' pot_ord_lin.dat"  with points pt 7 lc rgb "#d95f02" title "Lineal", \
     f_lin(x)  with lines lw 2 lc rgb "#d95f02" title "Ajuste Lineal", \
     "< awk -F'[:| ]+' '{print $2, $6}' pot_ord_bin.dat"  with points pt 5 lc rgb "#1b9e77" title "Binaria", \
     f_bin(x)  with lines lw 2 lc rgb "#1b9e77" title "Ajuste Binaria", \
     "< awk -F'[:| ]+' '{print $2, $6}' pot_ord_auto.dat" with points pt 9 lc rgb "#7570b3" title "Autoorganizada", \
     f_auto(x) with lines lw 2 dt 2 lc rgb "#7570b3" title "Ajuste Autoorg."

# 4. POTENCIAL - NO ORDENADO
set output "4_potencial_no_ordenado.png"
set title "Generador Potencial - Diccionarios No Ordenados"
a1 = 1e-9; b1 = 0; fit f_lin(x)  "< awk -F'[:| ]+' '{print $2, $6}' pot_des_lin.dat"  via a1, b1
a3 = 1e-9; b3 = 0; fit f_auto(x) "< awk -F'[:| ]+' '{print $2, $6}' pot_des_auto.dat" via a3, b3

plot "< awk -F'[:| ]+' '{print $2, $6}' pot_des_lin.dat"  with points pt 7 lc rgb "#d95f02" title "Lineal", \
     f_lin(x)  with lines lw 2 lc rgb "#d95f02" title "Ajuste Lineal", \
     "< awk -F'[:| ]+' '{print $2, $6}' pot_des_auto.dat" with points pt 9 lc rgb "#7570b3" title "Autoorganizada", \
     f_auto(x) with lines lw 2 dt 2 lc rgb "#7570b3" title "Ajuste Autoorg."

# 5. GAUSIANO - ORDENADO
set output "5_gausiano_ordenado.png"
set title "Generador Gausiano - Diccionarios Ordenados"
a1 = 1e-9; b1 = 0; fit f_lin(x)  "< awk -F'[:| ]+' '{print $2, $6}' gauss_ord_lin.dat"  via a1, b1
a2 = 1e-9; b2 = 0; fit f_bin(x)  "< awk -F'[:| ]+' '{print $2, $6}' gauss_ord_bin.dat"  via a2, b2
a3 = 1e-9; b3 = 0; fit f_auto(x) "< awk -F'[:| ]+' '{print $2, $6}' gauss_ord_auto.dat" via a3, b3

plot "< awk -F'[:| ]+' '{print $2, $6}' gauss_ord_lin.dat"  with points pt 7 lc rgb "#d95f02" title "Lineal", \
     f_lin(x)  with lines lw 2 lc rgb "#d95f02" title "Ajuste Lineal", \
     "< awk -F'[:| ]+' '{print $2, $6}' gauss_ord_bin.dat"  with points pt 5 lc rgb "#1b9e77" title "Binaria", \
     f_bin(x)  with lines lw 2 lc rgb "#1b9e77" title "Ajuste Binaria", \
     "< awk -F'[:| ]+' '{print $2, $6}' gauss_ord_auto.dat" with points pt 9 lc rgb "#7570b3" title "Autoorganizada", \
     f_auto(x) with lines lw 2 dt 2 lc rgb "#7570b3" title "Ajuste Autoorg."

# 6. GAUSIANO - NO ORDENADO
set output "6_gausiano_no_ordenado.png"
set title "Generador Gausiano - Diccionarios No Ordenados"
a1 = 1e-9; b1 = 0; fit f_lin(x)  "< awk -F'[:| ]+' '{print $2, $6}' gauss_des_lin.dat"  via a1, b1
a3 = 1e-9; b3 = 0; fit f_auto(x) "< awk -F'[:| ]+' '{print $2, $6}' gauss_des_auto.dat" via a3, b3

plot "< awk -F'[:| ]+' '{print $2, $6}' gauss_des_lin.dat"  with points pt 7 lc rgb "#d95f02" title "Lineal", \
     f_lin(x)  with lines lw 2 lc rgb "#d95f02" title "Ajuste Lineal", \
     "< awk -F'[:| ]+' '{print $2, $6}' gauss_des_auto.dat" with points pt 9 lc rgb "#7570b3" title "Autoorganizada", \
     f_auto(x) with lines lw 2 dt 2 lc rgb "#7570b3" title "Ajuste Autoorg."

unset output
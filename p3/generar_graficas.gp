set terminal pngcairo size 1000,700 enhanced font 'Arial,11'
set xlabel "Tamaño del diccionario (n)"
set ylabel "Tiempo medio de búsqueda (s)"
set grid
set key top left box opaque

# Función auxiliar en gnuplot que calcula la recta de ajuste (a*x + b) por mínimos cuadrados
fit_lin(file) = system(sprintf("awk -F'[:| ]+' '{x=$2; y=$6; sx+=x; sy+=y; sxx+=x*x; sxy+=x*y; n++} END {a=(n*sxy-sx*sy)/(n*sxx-sx*sx); b=(sy-a*sx)/n; printf \"%%g*x + %%g\", a, b}' %s", file))

# Función auxiliar que calcula el ajuste logarítmico (a*log(x) + b) por mínimos cuadrados
fit_log(file) = system(sprintf("awk -F'[:| ]+' '{x=log($2); y=$6; sx+=x; sy+=y; sxx+=x*x; sxy+=x*y; n++} END {a=(n*sxy-sx*sy)/(n*sxx-sx*sx); b=(sy-a*sx)/n; printf \"%%g*log(x) + %%g\", a, b}' %s", file))

# 1. UNIFORME - ORDENADO
set output "1_uniforme_ordenado.png"
set title "Generador Uniforme - Diccionarios Ordenados"
f1 = fit_lin("unif_ord_lin.dat")
f2 = fit_log("unif_ord_bin.dat")
f3 = fit_lin("unif_ord_auto.dat")
plot "< awk -F'[:| ]+' '{print $2, $6}' unif_ord_lin.dat"  with points pt 7 lc rgb "#d95f02" title "Lineal", \
     @f1 with lines lw 2 lc rgb "#d95f02" title "Ajuste Lineal", \
     "< awk -F'[:| ]+' '{print $2, $6}' unif_ord_bin.dat"  with points pt 5 lc rgb "#1b9e77" title "Binaria", \
     @f2 with lines lw 2 lc rgb "#1b9e77" title "Ajuste Binaria", \
     "< awk -F'[:| ]+' '{print $2, $6}' unif_ord_auto.dat" with points pt 9 lc rgb "#7570b3" title "Autoorganizada", \
     @f3 with lines lw 2 dt 2 lc rgb "#7570b3" title "Ajuste Autoorg."

# 2. UNIFORME - NO ORDENADO
set output "2_uniforme_no_ordenado.png"
set title "Generador Uniforme - Diccionarios No Ordenados"
f1 = fit_lin("unif_des_lin.dat")
f3 = fit_lin("unif_des_auto.dat")
plot "< awk -F'[:| ]+' '{print $2, $6}' unif_des_lin.dat"  with points pt 7 lc rgb "#d95f02" title "Lineal", \
     @f1 with lines lw 2 lc rgb "#d95f02" title "Ajuste Lineal", \
     "< awk -F'[:| ]+' '{print $2, $6}' unif_des_auto.dat" with points pt 9 lc rgb "#7570b3" title "Autoorganizada", \
     @f3 with lines lw 2 dt 2 lc rgb "#7570b3" title "Ajuste Autoorg."

# 3. POTENCIAL - ORDENADO
set output "3_potencial_ordenado.png"
set title "Generador Potencial - Diccionarios Ordenados"
f1 = fit_lin("pot_ord_lin.dat")
f2 = fit_log("pot_ord_bin.dat")
f3 = fit_lin("pot_ord_auto.dat")
plot "< awk -F'[:| ]+' '{print $2, $6}' pot_ord_lin.dat"  with points pt 7 lc rgb "#d95f02" title "Lineal", \
     @f1 with lines lw 2 lc rgb "#d95f02" title "Ajuste Lineal", \
     "< awk -F'[:| ]+' '{print $2, $6}' pot_ord_bin.dat"  with points pt 5 lc rgb "#1b9e77" title "Binaria", \
     @f2 with lines lw 2 lc rgb "#1b9e77" title "Ajuste Binaria", \
     "< awk -F'[:| ]+' '{print $2, $6}' pot_ord_auto.dat" with points pt 9 lc rgb "#7570b3" title "Autoorganizada", \
     @f3 with lines lw 2 dt 2 lc rgb "#7570b3" title "Ajuste Autoorg."

# 4. POTENCIAL - NO ORDENADO
set output "4_potencial_no_ordenado.png"
set title "Generador Potencial - Diccionarios No Ordenados"
f1 = fit_lin("pot_des_lin.dat")
f3 = fit_lin("pot_des_auto.dat")
plot "< awk -F'[:| ]+' '{print $2, $6}' pot_des_lin.dat"  with points pt 7 lc rgb "#d95f02" title "Lineal", \
     @f1 with lines lw 2 lc rgb "#d95f02" title "Ajuste Lineal", \
     "< awk -F'[:| ]+' '{print $2, $6}' pot_des_auto.dat" with points pt 9 lc rgb "#7570b3" title "Autoorganizada", \
     @f3 with lines lw 2 dt 2 lc rgb "#7570b3" title "Ajuste Autoorg."

# 5. GAUSIANO - ORDENADO
set output "5_gausiano_ordenado.png"
set title "Generador Gausiano - Diccionarios Ordenados"
f1 = fit_lin("gauss_ord_lin.dat")
f2 = fit_log("gauss_ord_bin.dat")
f3 = fit_lin("gauss_ord_auto.dat")
plot "< awk -F'[:| ]+' '{print $2, $6}' gauss_ord_lin.dat"  with points pt 7 lc rgb "#d95f02" title "Lineal", \
     @f1 with lines lw 2 lc rgb "#d95f02" title "Ajuste Lineal", \
     "< awk -F'[:| ]+' '{print $2, $6}' gauss_ord_bin.dat"  with points pt 5 lc rgb "#1b9e77" title "Binaria", \
     @f2 with lines lw 2 lc rgb "#1b9e77" title "Ajuste Binaria", \
     "< awk -F'[:| ]+' '{print $2, $6}' gauss_ord_auto.dat" with points pt 9 lc rgb "#7570b3" title "Autoorganizada", \
     @f3 with lines lw 2 dt 2 lc rgb "#7570b3" title "Ajuste Autoorg."

# 6. GAUSIANO - NO ORDENADO
set output "6_gausiano_no_ordenado.png"
set title "Generador Gausiano - Diccionarios No Ordenados"
f1 = fit_lin("gauss_des_lin.dat")
f3 = fit_lin("gauss_des_auto.dat")
plot "< awk -F'[:| ]+' '{print $2, $6}' gauss_des_lin.dat"  with points pt 7 lc rgb "#d95f02" title "Lineal", \
     @f1 with lines lw 2 lc rgb "#d95f02" title "Ajuste Lineal", \
     "< awk -F'[:| ]+' '{print $2, $6}' gauss_des_auto.dat" with points pt 9 lc rgb "#7570b3" title "Autoorganizada", \
     @f3 with lines lw 2 dt 2 lc rgb "#7570b3" title "Ajuste Autoorg."

unset output
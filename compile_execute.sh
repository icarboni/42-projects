c=0
while [ $c -le $1 ]
do
    echo
    if [ $c -le 9 ]
    then
        echo "EX0$c"
        gcc -Wall -Wextra -Werror "ex0$c/main.c" -o "ex0$c/main"
        ./"ex0$c/main"
        echo
        echo
        echo "Norminette"
        norminette "ex0$c/"ft_*""
    else 
        echo "EX$c:"
        gcc -Wall -Wextra -Werror "ex$c/main.c" -o "ex0$c/main"
        ./"ex$c/main"
        echo
        echo
        echo "Norminette"
        norminette "ex$c/"ft_*""
    fi
    let c++
    echo
    echo
done

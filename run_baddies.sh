for file in baddies/*.snk; do
    echo "./snki --test $file > ${file:r}.out"
    echo "./snki $file" > ${file:r}.log
    ./snki --test $file > ${file:r}.out
    ./snki $file >>& ${file:r}.log
done


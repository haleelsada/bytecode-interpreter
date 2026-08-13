echo "===== TEST SUITE FOR MINI SHELL ====="
echo ""

echo "1. Testing PATH lookup: ls"
ls
echo ""

echo "2. Testing echo"
echo Hello World
echo ""

echo "3. Testing quoted echo"
echo "This is a quoted string"
echo ""

echo "4. Testing cd builtin"
pwd
cd ..
pwd
cd -
echo ""

echo "5. Testing input redirection (<)"
cat < tests/input1.txt
echo ""

echo "6. Testing output redirection (>)"
echo "redirected text" > out1.txt
cat out1.txt
echo ""

echo "7. Testing simple pipeline"
echo ls -l | grep "mini"
echo ""

echo "8. Testing background process (&)"
sleep 1 &
echo "background command started"
echo ""


echo "9. Testing cat pipeline"
echo "sample text" | cat
echo ""

echo "10. Testing malformed input"
*&*&&9898
echo ""

echo "11. Testing multiple spaces and tabs"
        echo       spaced      out
echo ""

echo "12. Testing nested quotes"
echo "Hello 'inner quotes' world"
echo ""

echo "13. Testing multi-stage pipeline (if implemented)"
echo -e "a\nb\nc" | grep b | tr 'b' 'X'
echo ""


echo "14. Testing job control: background"
sleep 2 &
jobs
echo ""

echo "15. Testing long command handling"
echo a b c d e f g h i j k l m n o p q r s t u v w x y z
echo ""

echo "16. Testing empty command"
echo ""
echo ""



echo "===== END OF TEST SUITE ====="

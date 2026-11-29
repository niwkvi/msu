from derivative import findDerivative
from splitFuncs import tokenListToTree
from tokens import stringToTokens, tokensToString

with open("input.txt") as f:
    var = f.readline().strip()
    function = stringToTokens(f.readline().strip().replace(" ", ""))

if not function:
    raise SystemExit("Invalid expression")

tree = tokenListToTree(function)
derivative = findDerivative(tree, var)

print(tokensToString(derivative))

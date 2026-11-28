from tokens import *


def splitBraces(tokenList: list) -> (list, bool):
    if tokenList[0][0] == '(' and tokenList[-1][0] == ')':
        return [('(', None), tokenList[1:-1], (')', None)], True
    return tokenList, False


def splitBinOperation(tokenList: list, priority: int) -> (list, bool):
    # + - and * / are left-associative: split at the last top-level operator (a-b-c = (a-b)-c);
    # ^ is right-associative: split at the first one (a^b^c = a^(b^c))
    braceCounter, split = 0, None
    for i in range(len(tokenList)):
        if tokenList[i][0] == '(':
            braceCounter += 1
        elif tokenList[i][0] == ')':
            braceCounter -= 1
        elif tokenList[i][0] == 'bin' + str(priority) and braceCounter == 0:
            # a sign at the start or right after another operator is a unary minus/plus, not a split point
            if priority == 1 and i > 0 and tokenList[i - 1][0] in ('bin1', 'bin2', 'bin3', '('):
                continue
            split = i
            if priority == 3:
                break
    if split is None:
        return tokenList, False
    if priority == 1 and split == 0:
        return [[('num', '0')], tokenList[0], tokenList[1:]], True
    return [tokenList[:split], tokenList[split], tokenList[split + 1:]], True


def splitFun(tokenList: list) -> (list, bool):
    if tokenList[0][1] in funDict:
        return [tokenList[0], tokenList[1:]], True
    return tokenList, False


def tokenListToTree(tokenList: list) -> list:
    result, isSplit = splitBinOperation(tokenList, 1)
    if isSplit:
        result[0] = tokenListToTree(result[0])
        result[-1] = tokenListToTree(result[-1])
        return result

    result, isSplit = splitBinOperation(tokenList, 2)
    if isSplit:
        result[0] = tokenListToTree(result[0])
        result[-1] = tokenListToTree(result[-1])
        return result

    result, isSplit = splitBinOperation(tokenList, 3)
    if isSplit:
        result[0] = tokenListToTree(result[0])
        result[-1] = tokenListToTree(result[-1])
        return result

    result, isSplit = splitFun(tokenList)
    if isSplit:
        result[1] = tokenListToTree(result[1])
        return result

    result, isSplit = splitBraces(tokenList)
    if isSplit:
        result[1] = tokenListToTree(result[1])
        return result

    return result

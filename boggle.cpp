bool boggleHelper(const std::set<std::string>& dict,
                  const std::set<std::string>& prefix,
                  const std::vector<std::vector<char> >& board,
                  std::string word,
                  std::set<std::string>& result,
                  unsigned int r,
                  unsigned int c,
                  int dr,
                  int dc)
{
    // Stop if we moved off the board
    if(r >= board.size() || c >= board[r].size())
    {
        return false;
    }

    // Add the current letter
    word += board[r][c];

    bool isWord = (dict.find(word) != dict.end());
    bool isPrefix = (prefix.find(word) != prefix.end());

    // Backtrack immediately if this cannot possibly form a word
    if(!isWord && !isPrefix)
    {
        return false;
    }

    bool foundLongerWord = false;

    // If this is a prefix, try extending it in the same direction
    if(isPrefix)
    {
        foundLongerWord = boggleHelper(
            dict,
            prefix,
            board,
            word,
            result,
            r + dr,
            c + dc,
            dr,
            dc
        );
    }

    // Only add this word if a longer word was NOT found
    if(isWord && !foundLongerWord)
    {
        result.insert(word);
        return true;
    }

    return foundLongerWord;
}
// the basic types of the game: pieces, players and positions, with small helpers.
#pragma once

// what can stand on a square
enum class Piece { Empty, Red, Black, RedKing, BlackKing };

// who can be on turn
enum class Player { Red, Black };

// one square of the board
struct Position {
    int row;
    int col;
};

// true for a king of either colour.
// "inline" allows a function in a header that several files include
inline bool isKing(Piece p) {
    return p == Piece::RedKing || p == Piece::BlackKing;
}

// true if the piece is a man or a king of this player. an empty square belongs to nobody
inline bool belongsTo(Piece piece, Player player) {
    bool tworedpieces = piece == Piece::Red || piece == Piece::RedKing;
    bool twoblackpieces = piece == Piece::Black || piece == Piece::BlackKing;
    if (player == Player::Red && tworedpieces) {
        return true;
    }

    if (player == Player::Black && twoblackpieces) {
        return true;
    }
    return false;
}

// the other player
inline Player opponent(Player p1) {
    if (p1 == Player::Black) {
        return Player::Red;
    } else {
        return Player::Black;
    }
}

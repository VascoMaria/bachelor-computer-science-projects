/**
*    WordSearch-Trabalho de IP
* @author Andre Pereira - nº56298
* @author Vasco Maria - nº56374
*/
import java.util.Scanner;

public class WordSearch {
  public static void main(String[] args) {
    Scanner sc = new Scanner(System.in);
    PuzzleReader pReader = new PuzzleReader(args[0]);
    boolean available = pReader.isPuzzleAvailable();
    char[][] board = pReader.getPuzzle();
    String[] hiddenWord = pReader.getHiddenWords();
    if(!available){
      String error  = pReader.getErrorMsgs();
    }
    boolean validGame = isValidGame(board, hiddenWord);
    int raws = board.length;
    int[] move;
    int columns = board[0].length;
    int numberHiddenWord = hiddenWord.length;
    StringBuilder hidden = new StringBuilder();
    for(int i = 0;i<hiddenWord.length;i++){
      hidden.append(hiddenWord[i]);
    }
    String hiddenWordString = hidden.toString();
    if(validGame= true){
      printPuzzle(board, hiddenWord);
      move = readMove(sc, raws, columns);
      if(findWord(board, move, hiddenWord) == hiddenWordString.toString()){
        numberHiddenWord--;
        System.out.println("Você encontrou a palavra "+hiddenWord+". Faltam: "+numberHiddenWord);

      }
    }
    if(numberHiddenWord ==0){
      System.out.println("Você encontrou todas as palavras");
    }

}

  /** A função isHidden verifica se word está escondida em alguma linha
  * ou coluna de board, na ordem normal ou invertida
  * @param board é a matriz
  * @param word é a palavra que vai verificar se está na board
  * @requires word!=null;
  * @return inBoard se for true a word esta contida na matriz se for false nao esta contida
  */


  public static boolean isHidden(char[][] board, String word) {
    boolean inBoard = false;
    StringBuilder sb = new StringBuilder(board.length);
    sb.append(word);
    sb.reverse();
    String reverseWord = sb.toString();
    for (int i = 0; i < board.length; i++) {
      sb.delete(0, sb.length());

      for (int j = 0; j < board[0].length; j++) {
        sb.append(board[i][j]);
      }

      String line = sb.toString();
      System.out.print(line + "\n \n");
      if(line.equals(word) || line.equals(reverseWord)) {
        inBoard = true;
      }
    }
    for (int i = 0; i < board[0].length; i++) {
      sb.delete(0, sb.length());

      for (int j = 0; j < board.length; j++) {
        sb.append(board[j][i]);
      }

      String coll = sb.toString();
      System.out.print(coll + "\n");
      if(coll.equals(word) || coll.equals(reverseWord)) {
        inBoard = true;
      }
    }
    return inBoard;
  }

/** A função isValidGame verifica para todo o 0<=i<=hiddenWords.length a palavra
* hiddenWord[i] está escondida em board
* A função verifica se a palavra hiddenWord está escondida em board
* @param board é matriz
* @param hiddenWord vai ser a palvra escondida a ser verificada em board
* @requires hiddenWord!=null
* @return reply
*/

  public static boolean isValidGame(char[][] board, String[] hiddenWord) {
    boolean reply = true;
    for (int i = 0; i < hiddenWord.length; i++) {
      if (!isHidden(board, hiddenWord[i])){
        reply = false;
      }
    }
    return reply;
  }


  /** A função isValidMove verifica se move tem quatros elementos e são efetivamente
  * linhas e colunas da quadricula , e se definem posições contíguas todas na mesma linhas
  * ou na mesma coluna
  * @param move
  * @param rows são as linhas
  * @param columns são as colunas
  * @requires move!=null && rows>0 && columns>0
  * @return isValid retorna se é possivel ou nao (true ou false)
  */

  public static boolean isValidMove( int[] move, int rows, int columns) {
    boolean isValid = false;
    if (move.length == 4){
      if (move[0] >= 0 && move[1] >= 0 && move[2] >= 0 && move[3] >= 0 &&
          move[0] == move[2] && move[2] <= rows && move[3] <= columns && move[1]<=columns && move[0]<=rows) {
        isValid = true;
      }
      else if (move[0] >= 0 && move[1] >= 0 && move[2] >= 0 && move[3] >= 0 &&
               move[1] == move[3] && move[2] <= rows && move[3] <= columns && move[1]<=columns && move[0]<=rows) {
        isValid = true;
      }
    }
    return isValid;
  }

/** A função readMove lẽ a jogada através do canal dado
* @param sc Scanner do canal dado
* @param rows
* @param columns
* @requires sc!=null && rows>0 && columns>0
* @return move retorna um vetor com a jogada
*/


  public static int[] readMove (Scanner sc, int rows, int columns) {
    int[] move = {-1, -1, -1, -1};
    boolean isValid = true;
    String moveString;
    do{
      System.out.print ("Give your move: ");

      for (int i = 0; i < 4; i++){
        if (sc.hasNextInt()){
          move[i] = sc.nextInt();
        }
      }
      if(!isValidMove (move, rows, columns)){
        isValid = false;
        System.out.println ("Your move is invalid!");
        System.out.println ();
      }
      else {

      }
    } while (!isValid);
    return move;
  }

/** A função findWord verifica se alguma das palavras esconddias foram
* encontradas na jogada move
* @param board
* @param move
* @param hiddenWord
* @return word vai devolver a palvra escondida ou null se nao tiver sido encontrada
*/


  public static String findWord (char[][] board, int[] move, String[] hiddenWord) {

    StringBuilder sb = new StringBuilder();
    String word = null;
    StringBuilder hidden = new StringBuilder();
    for(int i = 0;i<hiddenWord.length;i++){
      hidden.append(hiddenWord[i]);
    }
    if (move[0] == move[2]){
      for (int i = move[1] - 1; i < move[3]; i++) {
        sb.append(board[move[0] - 1][i]);
      }
    }
    else if (move[1] == move[3]) {
      for (int i = move[0] - 1; i < move[2]; i++){
        sb.append(board[move[0] - 1][i]);
      }
    }
    String moveWord = sb.toString();
    String reverseMoveWord = (sb.reverse()).toString();
    for (int i = 0; i < hiddenWord.length; i++){
      if(moveWord.equals(hiddenWord[i]) || reverseMoveWord.equals(hiddenWord[i])){
        word = hidden.toString();

      }
    }
    return word;
  }

/** A função printPuzzle imprime a quadrícula e o numero de palavras que ele
* tem esconddias
* @param board é a matriz
* @param hiddenWord
* @requires hiddenWord !=null
*/


  public static void printPuzzle (char[][] board, String[] hiddenWord){
    System.out.print("   ");
    for(int i = 1;i<=board[0].length;i++){
      if(i<16)
      System.out.print(i + "  ");
    }
    for (int i = 0; i< board.length; i++){
      if(i<9)
      System.out.print("\n" + (1 + i)+ "   ");
      else
      System.out.print("\n"+ (1 + i) + "  ");
      for(int j = 0; j<board[0].length; j++){
        if(j<9)
        System.out.print(board[i][j] + "  ");
        else
          System.out.print(board[i][j] + "   ");
      }
    }

    System.out.print ("\n Hidden words: " + hiddenWord.length);

  }


}

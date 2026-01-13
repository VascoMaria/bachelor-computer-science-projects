/** Trabalho de IP
* @author Vasco Maria -56374
* @author Andre Pereira -56298
*/
public class NumberSearch{
  public static void main(String[] args) {
    System.out.println(digits(24565760));
    System.out.println(reverseDigits(24565760));
    System.out.println(isSubsequence(13,123));
    System.out.println(subsquence(1257,1,3));
    System.out.println(isValidRow(10,digits(10)));
    System.out.println(isValidSequence(digits(1),1));
    System.out.println(Verifica());
    System.out.println(Verifica2());
  }
  /**   A Função digits devolve o numero de digitos
  * @param g, numero inteiro que será analisado a quantidade de digitos
  * @requires g, ser inteiro
  * @return ContDig, numero de digitos de g
   */
    public static int digits(int g){
      int digits = 0;
      int x= 0;
      int ContDig = 1;

      while (g != 0){
        //vai divindido por 10 ate nao conseguir mais
        g = g/10;
        if (g < 1) {
          x=0;
        }
          else {
            //vai contando os digitos
          ContDig = ContDig + 1;
        }

      }
      return ContDig;
    }
    /**  A Funçao reverseDigits devolve os digitos na ordem inversa
    * @param g, numero inteiro com um sequencia de digitos
    * @param numeroInvertido, numero que guarda os numeros da sequencia mas do fim para o inicio
    * @requires g,ser inteiro ,ser positivo e ter no maximo 9 digitos
    * @return numeroInvertido, devolve os numeors invertidos de g
    */
    public static  int reverseDigits(int g){

      int numeroInvertido = 0;

      while (g> 0) {
          numeroInvertido = numeroInvertido *10;
          numeroInvertido = numeroInvertido + (g % 10);
          g = g / 10;
      }
      return numeroInvertido;

    }
    /**  A funçao potencia calcula a potencia de um numero
    *  @param base, base da potencia
    *  @param expoente, expoente da potencia
    *  @return potencia, devolve o resultado da potencia
    */
      public static int potencia(int base, int expoente){

        if(base == 1){
          return 1;
        }
        int potencia = 1;

        for (int i = 0; i < expoente; i++) {
          potencia *= base;
        }
        return potencia;
      }
/** A função isSubsequence indica se a sequencia de digitos é uma subSquencias
* @param num1, numeros escolhidos
* @param num2, sequencia principal que será analisada se num1 estiver dentro
* @requires num1, ser positivo e inteiro
* @requires num2, ser positivo,inteiro e maior que num1
* @return false, se num1 nao estiver dentro de num2 ou for maior que num2
* @return true, se num1 fizer parte de num2
*/
      public static boolean isSubsequence (int num1, int num2){
    int subSquencias;
    if (num1 > num2){
      return false;
    }
    for (int i = 1; i <= digits(num2); i++){
      for (int j = 0; j < i; j++){
        subSquencias = ((num2%potencia(10,i) / potencia (10,j)));
        if (subSquencias == num1 || reverseDigits(subSquencias) == num1 && subSquencias != 0 ){
          return true;
        }

      }
    }
    return false;
  }

    public static int subsquence(int num1, int from, int to){
      int subsquence=0;
      num1=reverseDigits(num1);
      subsquence = ((num1%potencia(10,to)/potencia(10,from-(potencia(10,0)))));
      return reverseDigits(subsquence);
    }

    public static boolean isValidRow(int num1,int numberDigits){
      int validRow;
      if(num1+1>0){
        if(numberDigits==digits(num1)){
          for(int i=1;i<=digits(num1);i++){
            validRow=(num1%potencia(10,i)/potencia(10,i-potencia(10,0)));
            if(validRow==0){
              return false;
            }
          }
          return true;
        }
      }
      return false;
    }
/**   A funçao isValidSequence
* @param num1, numero inteiro positivo
* @param numberDigits, numero inteiro positivo
* @requires num1>0 && numberDigits>0
* @return se for verdade ou se for falso
 */
    public static boolean isValidSequence(int numberDigits,int num1){
      int validsequence;
      // Verifica se num1 é positivo
      if(num1>0){
        if(numberDigits>=digits(num1)){
          // num tem no maximo numberDigits
          for(int i=1;i<=digits(num1);i++){
            validsequence=(num1%potencia(10,i)/potencia(10,i-potencia(10,0)));
            if(validsequence==0){
              return false;
            }
          }
          return true;
        }
      }
      return true;
    }

    public static boolean Verifica(int numberDigits, int row, int sequence){
      if(numberDigits<=0){
        return false;
      }

      else(){
        if(isValidRow(row,numberDigits)==true && isValidSequence(numberDigits,sequence)==true){
        return são ambos válidos;
        }
        else if(isValidRow(row,numberDigits)==true && isValidSequence(numberDigits,sequence)==false){
        return row é válido;
        }
        else(isValidRow(row,numberDigits)==false && isValidSequence(numberDigits,sequence)==true){
        return sequence é válido;
        }
      }
    }

    public static boolean Verifica2(int row, int from, int to){
      if(subsquence(row,from,to)==false){
        return não é valido ;
      }
      else(subsquence(row,from,to)==true){
        return digits(row);
      }
    }


}

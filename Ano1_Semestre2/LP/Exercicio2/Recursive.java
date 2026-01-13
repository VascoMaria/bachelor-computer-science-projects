/**
 * 
 * @author Vasco Maria fc56374
 *
 */
public class Recursive {
	
	public static final String EOL = System.getProperty("line.separator");
	
	/**
	 * A função dado um inteiro positivo n devolve o produto
	 *  de todos os inteiros entre 1 e n
	 *  
	 * @param n numero inteiro que vai ser feito de 1 ate n a multiplicaçao entre os numeros
	 * @return resultado da multiplicação
	 */
	static long product(int n) {
		long resultado;
		if(n==1) {
			resultado = 1;
		} else {
			resultado = n*product(n-1);
		}return resultado;
	}

	/**
	 * A funçao recebe um inteiro positivo n e devolve o 
	 * número de dígitos de n
	 * 
	 * @param n numero inteiro que vai ser analisado o numero de digitos 
	 * @return count que é o  contador que devolve o numero de digitos 
	 */
	static int numberDigits(int n) {
		int count =1;
		if(n/10 == 0) {
			count=1;
		} else {
			count = count + numberDigits(n/10);
			
		} return count;
	}
	
	/**
	 *A função e recebe um vetor de inteiros v e devolve um vetor de dois inteiros tal 
	 *que a componente de índice 0 é o menor valor em v e a de índice 1 é o maior valor em v
	 * 
	 * @param v vetor com elementos inteiros a serem analisados qual o maior e o menor elemento
	 * @return v2 devolve um vetor que no indice 0 vai ser o menor numero em v e no indice 1 vai ser o maior numero de v
	 */
	static int[] minimumMaximum(int[]v) {
		int tamanho = v.length;
		int [] v2 = new int [2];
		v2[0]=minimo(v, tamanho);
		v2[1]=maximo(v, tamanho);
		return v2;
	}

	private static int minimo(int[]v, int n) {		
		if(n-1 == 0) {
			return v[0];
		}
		else {
			return Math.min(v[n-1], minimo(v, n-1));
		}
	}
	
	private static int maximo(int[]v, int n) {		
		if(n-1 == 0) {
			return v[0];
		}
		else { 
			return Math.max(v[n-1], maximo(v, n-1));
		}
	}
	
	/**
	 * A função recebe uma string s e verifica se s é um palíndromo
	 * 
	 * @param s String a ser analisada 
	 * @return devolve true ou false se s é igual a essa mesma string invertida
	 * @requires s têm que ser uma string nao nula e nao vazia 
	 */
	static boolean isPalindrome(String s) {
		char[] v = s.toCharArray();
		int j = v.length;
		int i =0;
		return isPalindromeAxi(v,i,j-1,j);
		
	}
	
	private static boolean isPalindromeAxi(char[]v,int i , int j, int tamanho) {
	if(tamanho%2 ==0) {	
		if(i>j && v[i]==v[j]) {
			return true;
		}else {
			if(v[j]==v[i]) {
				return isPalindromeAxi(v,i+1,j-1,tamanho);
			}
		}
		return false;
	}			
	else {
		if(j==i) {
			v[i]=v[j];
			return true;
		}else {
			if(v[j]==v[i]) {
				return isPalindromeAxi(v,i+1,j-1,tamanho);
			}
		}
		return false;
		}
	}
	
	/**
	 * A função devolve uma string representando um histograma ou gráfico de barras, com as barras 
	 * na horizontal, onde cada barra corresponde a v[i] asteriscos
	 * 
	 * @param v veter de inteiros que tem a quantidade de astericos a colocar nas barras do histograma
	 * @return devolve uma string representando um histograma ou gráfico de barras
	 * @requires os elementos de do vetor v nao podem ser negativos 
	 */
	static String histogram(int[] v) {
		StringBuilder sb = new StringBuilder();
		int j =v.length;
		StringBuilder  histograma = histogramaAxi(v,j,0,sb);
		return histograma.toString();
	}
		
	private static StringBuilder histogramaAxi (int[ ]v, int j , int i , StringBuilder sb) {
		if(i==j) {
			return sb;
		}
		else {
			 sb.append(astericos(v[i])+ EOL);
			 return histogramaAxi(v,j,i+1,sb);
		}
	}

	private static String astericos(int num) {
	    StringBuilder builder = new StringBuilder();
	    builder.append('|');
	    for (int j = 1; j <= num; j++) {
	        builder.append('*');
	    }
	    return builder.toString();
	}
	
	
	/**
	 * A função calcula o n-ésimo elemento de uma sequência
	 * 
	 * @param n elemnto a ser calculado nessa sequencia 
	 * @return devolve a soma dos n-ésimos (n-2)+(n-3)
	 * @requires n têm que ser um inteiro positivo
	 */
	static long sequence(int n) {
		long [] mem = new long [n+1];
		for(int i =0;i<=n;i++) {
			mem[i]=-1;
		}
		return fib(mem, n);
	}
	
	private static long fib(long [] v,int n) {
		long resultado;
		if(v[n]!=-1) {
			resultado =v[n];
			return resultado;
		}
		else {
			if( n==1 || n==2 || n==3) {
				v[n]=1;
				resultado=v[n];
				return resultado;
			}
			else {
				v[n] = fib(v, n-2) + fib(v, n-3);
				resultado = v[n];
				return resultado;
			}
		}
	}
}

package alunosExercise0;
import java.io.File;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.PrintWriter;
import java.util.Scanner;

/**
 * 
 * @author Vasco Maria - fc56374
 *
 */

public class Exercise0 {
	/**
	 * 
	 * @param fileIn ficheiro de texto que cópia 
	 * @param fileOut  é a cópia do ficheiro de texto fileIn
	 * @throws FileNotFoundException
	 */
	public static void copyText (String fileIn, String fileOut) throws FileNotFoundException {

		Scanner sc = new Scanner(new File(fileIn));
		PrintWriter writer = new PrintWriter(new File(fileOut));
		
		while(sc.hasNext()) {
			String texto = sc.nextLine();
			writer.println(texto);
			
		}
		sc.close();
		writer.close();
	}
	/**
	 * 
	 * @param fileIn contém apenas linhas com números inteiros 
	 * @param fileOut escreve os números ao quadrado do fileIn
	 * @throws FileNotFoundException
	 */
	public static void writeSquares (String fileIn, String fileOut) throws FileNotFoundException{
		
	Scanner sc = new Scanner(new File(fileIn));
	PrintWriter writer = new PrintWriter(new File(fileOut));
	
	while(sc.hasNextInt()) {
				int squares = sc.nextInt();
		writer.println(squares*squares);
			
	}
	sc.close();
	writer.close();
	}
	/**
	 * 
	 * @param fileIn ficheiro que contém apenas linhas com números inteiros
	 * @param fileOut guarda todos os inteiros contidos no ficheiro de texto de nome fileIn que são múltiplos de n
	 * @param n numero que os números em fileIn têm que ser multiplos
	 * @requires n>0 && n!=0
	 * @throws FileNotFoundException
	 */
	public static void writeMultiples (String fileIn, String fileOut, int n) throws FileNotFoundException{
	Scanner sc = new Scanner(new File(fileIn));
	PrintWriter writer = new PrintWriter(new File(fileOut));
		
	while(sc.hasNextInt()) {
		int num= sc.nextInt();
		if(num%n==0) {
						writer.println(num);
		}
	}
	sc.close();
	writer.close();
}
	/**
	 * 
	 * @param fileIn ficheiro que contém frases
	 * @param fileOut copia as linhas de fileIn , convertendo as letras todas em minúsculas e todas em maiúsculas,linha sim linha não
	 * @throws FileNotFoundException
	 */
	public static void lowerUpper (String fileIn, String fileOut) throws FileNotFoundException{
		Scanner sc = new Scanner(new File(fileIn));
		PrintWriter writer = new PrintWriter(new File(fileOut));
		int count =1;
		while(sc.hasNext()) {
			
			String texto = sc.nextLine();
			
			 if(count%2 != 0) {
			writer.println(texto.toLowerCase());}
			 else {  
			writer.println(texto.toUpperCase());
			}
			 count++;
			
		}
		sc.close();
		writer.close();
	}
	/**
	 * 
	 * @param fileIn ficheiro que contém apenas linhas com números inteiros
	 * @param fileOut cópia os inteiros que aparecem num ficheiro de texto de nome fileIn que também aparecem no vetor values
	 * @param values vetor com inteiros 
	 * @throws FileNotFoundException
	 */
	public static void commonElements (String fileIn, String fileOut, int[] values) throws FileNotFoundException{ 
		Scanner sc = new Scanner(new File(fileIn));
		PrintWriter writer = new PrintWriter(new File(fileOut));
		
		while(sc.hasNextInt()) {
			int numero = sc.nextInt();
			for(int i =0 ;i<values.length;i++) {
				if(values[i]==numero) {
					writer.println(numero);
				}
			}
		}
		sc.close();
		writer.close();
			
	}
}

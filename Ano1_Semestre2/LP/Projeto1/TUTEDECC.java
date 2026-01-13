import java.io.File;
import java.io.FileNotFoundException;
import java.io.PrintWriter;
import java.util.Scanner;
/**
 * 
 * @author Vasco Maria fc56374
 *
 */
public class TUTEDECC {
	/**
	 * A função escreve para o ficheiro de nome fileOut as linhas do ficheiro de texto de nome fileIn 
	 * que estão numa posição que é múltipla de n
	 * 
	 * @param fileIn O nome do ficheiro de entrada
	 * @param n vai ser o numero que se verifica se é multiplo
	 * @param fileOut O nome do ficheiro de saida
	 * @throws FileNotFoundException
	 * @requires A variavel n têm que ser um inteiro && n!=null && n>0 && fileIn!=null && fileOut!=null
	 */
	static void copyPositionMultiple (String fileIn, int n, String fileOut) throws FileNotFoundException{
		Scanner sc = new Scanner(new File(fileIn));
		PrintWriter pw = new PrintWriter(fileOut);
		int count =1;
		while(sc.hasNextLine()){
		String linha = sc.nextLine();
			if(count%n==0) {
				pw.println(count+": "+linha);
			}
			count++;
		}
		sc.close();
		pw.close();
	}
	/**
	 * A função escreve as linhas do ficheiro de nome fileIn para o ficheiro de nome fileOut 
	 * substituindo todas as vogais do texto pelo caráter c
	 * 
	 * @param fileIn nome do ficheiro de entrada
	 * @param c caracter que vai substituir as vogais na frase
	 * @param fileOut nome do ficheiro de saida
	 * @throws FileNotFoundException
	 * @requires c!=null && fileIn!=null && fileOut!=null
	 */
	static void vowelSubstitution (String fileIn, char c, String fileOut) throws FileNotFoundException{
		Scanner sc = new Scanner(new File(fileIn));
		PrintWriter pw = new PrintWriter(fileOut);
		
		while(sc.hasNextLine()) {
			String linha = sc.nextLine();
			char[] v = linha.toCharArray();
			for(int i=0;i<v.length;i++) {
				if(v[i]=='a' || v[i]=='e'  || v[i]=='i' || v[i]=='o' || v[i]=='u' || v[i]=='A' || v[i]=='E'  || v[i]=='I' || v[i]=='O' || v[i]=='U') {
					v[i]=c;
					}			
			}
			for(int i=0;i<v.length;i++) {
				pw.print(v[i]);
			}
			pw.println("");
		}
		sc.close();
		pw.close();
	}
	/**
	 * A função lê as linhas do ficheiro e devolve um array com n elementos, contendo na 
	 * posição do array a média dos tamanhos das palavras na linha 
	 * 
	 * @param fileIn nome do ficheiro de entrada
	 * @param n numero de linhas no minimo que o ficheiro pode ter
	 * @return v vai devolver um array com n elementos
	 * @throws FileNotFoundException
	 * @requires n!=null && n>0 && fileIn!=null && o ficheiro ter mais ou iguais numeros de linhas que n
	 */
	static int[] averageWordSize (String fileIn, int n) throws FileNotFoundException{
		Scanner sc = new Scanner(new File(fileIn));
		int posição=0;
		int[] v=new int [n];
		while(sc.hasNextLine()) {
			double numerador=0;
			String linha = sc.nextLine();
			String linha1=linha.trim();
			String[] palavras=linha1.split("\\s*[ ,.]\\s*");
			for(int i=0;i<palavras.length;i++) {
				numerador=palavras[i].length()+numerador;
			}
			v[posição]=(int) ((numerador/palavras.length) + 0.5);
			posição++;			
		}
		sc.close();
		return v;
	}
	/**
	 * A função para cada linha do ficheiro de nome fileIn, escreve uma linha no 
	 * ficheiro de nome fileOut com o nº da linha e a última palavra dessa linha
	 * 
	 * @param fileIn nome do ficehiro de entrada
	 * @param fileOut nome do ficheiro de saida
	 * @throws FileNotFoundException
	 * @requires fileIn != null && fileOut != null
	 */
	static void oneWordPerLine (String fileIn, String fileOut) throws FileNotFoundException{
		Scanner sc = new Scanner(new File(fileIn));
		PrintWriter pw = new PrintWriter(fileOut);
		int count =1;
		while(sc.hasNextLine()) {
			String linha = sc.nextLine();
			String linha1=linha.trim();
			String[] palavras=linha1.split("\\s*[ ,.]\\s*");
			pw.println(count+" "+palavras[palavras.length-1]);
			count++;
		}		
		sc.close();
		pw.close();
		
	}
	/**
	 * A função escreve no ficheiro de nome fileOut linhas iguais às do ficheiro de nome fileIn 
	 * mas em que todas as palavras sofrem a seguinte transformação se as palavras forem maiores
	 * ou igual a n os ultimos n carateres dessa palavra passam para as n primeiras posições da palavra
	 * 
	 * @param fileIn nome do ficehiro de entrada
	 * @param n numero que indica quantos carateres sofrem alteraçao do fim da palavra para o inico e numero que compara o 
	 * 			tamanho da palavra para verificar se ocorre ou não a transformação
	 * @param fileOut nome do ficheiro de saida
	 * @throws FileNotFoundException
	 * @requires n>0 && fileIn != null && fileOut != null
	 */
	static void rotateEveryWord (String fileIn, int n, String fileOut)throws FileNotFoundException{
		Scanner sc = new Scanner(new File(fileIn));
		PrintWriter pw = new PrintWriter(fileOut);
		while(sc.hasNextLine()) {
			String linha = sc.nextLine();
			String linha1=linha.trim();
			String[] palavras=linha1.split("\\s*[ ,.]\\s*");
			for(int i =0;i<palavras.length;i++) {
				if(palavras[i].length()>n) {
					char [] v= palavras[i].toCharArray();
					char[] ultimos= new char[n];  //vao ser os primeiros
					char[]primeiros= new char[v.length-n];
					char[]juntos= new char[primeiros.length+ultimos.length];
					int b=0;
					int c=0;
					for(int j=v.length-n;j<v.length;j++) {
						ultimos[b]=v[j];
						b++;						
					}
					for(int j=0;j<v.length-n;j++) {
						primeiros[j]=v[j];
					}
					for(int j=0;j<n;j++) {
						juntos[j]=ultimos[j];
					}
					for(int j=n;j<v.length;j++) {
						juntos[j]=primeiros[c];
						c++;
					}
					for(int j=0;j<juntos.length;j++) {
						pw.print(juntos[j]);						
					}
					if(i!=palavras.length-1) {						
						pw.print(" ");
					}

				}else {
					if(i==palavras.length-1) {
						pw.print(palavras[i]);
					}
					else {
						pw.print(palavras[i]+" ");
					}
				}
			}pw.println("");
		}
		sc.close();
		pw.close();
	}
	/**
	 * A função copia linhas do ficheiro de nome fileIn para o ficheiro de nome fileOut, trocando, em cada par de linhas 
	 * seguidas, a palavra na posição k da 1ª linha com a palavra na posição k+1 da 2ª linha, para valores ímpares de k.
	 * 
	 * @param fileIn nome do ficehiro de entrada
	 * @param fileOut nome do ficheiro de saida
	 * @throws FileNotFoundException
	 * @requires fileIn != null && fileOut != null
	 */
	static void switchNextWordNextLine (String fileIn, String fileOut) throws FileNotFoundException{       
		Scanner sc = new Scanner(new File(fileIn));
		PrintWriter pw = new PrintWriter(fileOut);
		while(sc.hasNextLine()) {
			String linha = sc.nextLine();
			String[] palavras =linha.split("\\s*[ ,.]\\s*");
			if(sc.hasNextLine()) {
				String linha2=sc.nextLine();
				String[] palavras2 =linha2.split("\\s*[ ,.]\\s*");
				String[] troca2 = new String[palavras2.length/2+2]; //pares
				String[] troca1 = new String[palavras.length/2+2]; //impares
				int b=0;
				int c=0;
				for(int i=1;i<palavras2.length;i=i+2) {
					troca2[b]=palavras2[i];
					b++;				
				}
				for(int i=0;i<palavras.length;i=i+2) {
					troca1[c]=palavras[i];
					c++;
				}
				b=0;
				for(int i=0;i<palavras.length;i=i+2) {
					if(troca2[b]!=null) {
						palavras[i]=troca2[b];
						b++;
					}					
				}
				c=0;
				for(int i=1;i<palavras2.length;i=i+2) {
					if(troca1[c]!=null) {
						palavras2[i]=troca1[c];
						c++;
					}
				}
				for(int i=0;i<palavras.length;i++) {
					pw.print(palavras[i]);
					if(i!=palavras.length-1) {
						pw.print(" ");
					}
				}
				pw.println("");
				for(int i=0;i<palavras2.length;i++) {
					pw.print(palavras2[i]);
					if(i!=palavras2.length-1) {
						pw.print(" ");
					}
				}
				pw.println("");
			}
			else {	pw.print(linha);
					pw.println("");			
				
			}
		}		sc.close();
				pw.close();
	}
}

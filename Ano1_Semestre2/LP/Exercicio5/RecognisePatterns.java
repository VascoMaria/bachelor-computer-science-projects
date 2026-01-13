import java.io.File;
import java.io.FileNotFoundException;
import java.io.PrintWriter;
import java.util.LinkedList;
import java.util.List;
import java.util.Scanner;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * Class to recognise some patterns of regular expressions and to use them to analyse the
 * contents of file "in.txt"
 * 
 * @author Vasco Maria fc56374
 *
 */
public class RecognisePatterns {

	/**
	 * Recebe uma string e verifica se s é um nome de classe válido em Java
	 * @param s String a ser verificada se tem um padrao de um nome de classe em java
	 * @return true ou false depende se a string contem um padrao de um nome de classe 
	 */
	public static boolean isJavaClassIdentifier(String s) {
		Pattern  myPat = Pattern.compile("([A-Z]([a-z]|[0-9]|[_]|[$]){1,})|[A-Z]");
		Matcher myMatch = myPat.matcher(s);
		if (myMatch.find()){
			return true;
		}
		return false;

	}
	
	/**
	 * Recebe uma string s e verifica se a string contém um padrao do genero de horas digitais
	 * @param s string a ser verificade se contem o padrao de horas digitais 
	 * @return true ou false caso a string contenha o padrao
	 */
	public static boolean matchTimeStampLiteral(String s) {
		Pattern  myPat = Pattern.compile("\\s([0-1]?\\d|2[0-3])(?::([0-5]?\\d))?(?::([0-5]?\\d\\.?\\d{1,}))\\s"
				+ "|\\s([0-1]?\\d|2[0-3])(?::([0-5]?\\d))?(?::([0-5]?\\d))\\s");
		Matcher myMatch = myPat.matcher(s);
		if (myMatch.find()){
			return true;
		}
		return false;
	}
	
	
	/**
	 * Verifica se existe na string os padroes < elem1, elem2, …, elemn > ou elemfirst | < elem1, elem2, …, elemn >
	 * caso existir devolve true caso contrario devolve false
	 * @param s recebe uma string que se vai verificar se contem a representaçao de um dos formatos
	 * @return true ou false depende se existir na string os padroes
	 */
	public static boolean matchListNotation(String s) {
		Pattern  myPat = Pattern.compile("((\\s{0,}[<]((\\s{0,}[0-9]{1,}[,]){1,}\\s{0,}[0-9]{1,}\\s{0,})[>])|"
				+ "\\s{0,}[<]\\s{0,}[>]\\s{0})|((\\s{0,}[0-9]{1,}\\s{0,}[|]){1,}((\\s{0,}[<]\\s{0,}[>]\\s{0,})|"
				+ "\\s{0,}[<]((\\s{0,}[0-9]{1,}[,]){1,}\\s{0,}[0-9]{1,}\\s{0,})[>]\\s{0,}))");
		Matcher myMatch = myPat.matcher(s);
		if (myMatch.find()){
			return true;
		}
		return false;
	}
	
	/**
	 * Reconhece todas as ocorrencias de números em notação científica numa string
	 * @param s recebe uma string s que verifica a ocorrencia de números em notação científica 
	 * @return devolve a lista com todos os valores que ocorria na string em notação científica 
	 */
	public static List<Double> numbersInScientificNotation(String s) {
		Pattern myPat = Pattern.compile("([+]|[-]){0,1}[0-9]{1,}[.]{0,1}[0-9]{1,}[E]([+]|[-]){0,1}[0-9]{1,}");
		Matcher myMatch = myPat.matcher(s);
		List<Double> found = new LinkedList<>();
		while (myMatch.find()) {
			found.add(Double.valueOf(myMatch.group()));
			}
		return found;
	}
	
	public static void main(String[] args) throws FileNotFoundException {
		Scanner in = new Scanner (new File("in.txt"));
		PrintWriter out = new PrintWriter("out.txt");

		if (in.hasNextLine()) {
			boolean isIdentifier = isJavaClassIdentifier(in.nextLine());
			out.println("Is the whole line 1 a java class identifier? " + isIdentifier );
		}
		int lineNo = 2;
		while (in.hasNextLine()) {
			String linha = in.nextLine();
			if (matchTimeStampLiteral(linha))
				out.println("Line " + lineNo + " contains at least one time stamp literal");
			if (matchListNotation(linha))
				out.println("Line " + lineNo + " contains at least one list");
			List<Double> doublesList = numbersInScientificNotation(linha);
			if (!doublesList.isEmpty()) {
				out.print("Line " + lineNo + " contains at least one number in scientific notation. ");
				out.print("List of recognised numbers: ");
				out.println(doublesList.toString());
			}
			
			lineNo++;
		}
		
		in.close();
		out.close();
	}
	
}

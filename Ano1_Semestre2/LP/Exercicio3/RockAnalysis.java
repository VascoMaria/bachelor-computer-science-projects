import java.io.File;
import java.io.FileNotFoundException;
import java.util.LinkedList;
import java.util.List;
import java.util.Scanner;
/**
 * 
 * @author Vasco Maria fc56374
 *
 */
public class RockAnalysis {
	/**
	 * Metodo que calcula a altura de uma rocha atraves dos pedaços dessa rocha dados
	 * eu fiz este metodo a pensar nas areas de cada pedaço e ia somando cada area ate ter um total
	 * dps de ter o total de todas as somas das areas basta dividir pela a largura original da
	 * rocha que vai dar a altura original da rocha original
	 * @param filename nome do ficheiro .rock
	 * @return devolve a altura original da rocha 
	 * @throws FileNotFoundException
	 * @requires o formato do filename ser .rock
	 */
	static int computeOriginalHeight(String filename) throws FileNotFoundException {
		Scanner sc = new Scanner(new File(filename));
		int larguraOriginal = sc.nextInt();
		int numeroPedacos = sc.nextInt();
		int contador=0;
		int alturaPedaco;
		int alturaOriginal = 0;

		while(sc.hasNext()) {
		int largura1 = sc.nextInt()	;
		int altura1 = sc.nextInt()	;		
		contador+= largura1*altura1;
		}
		alturaOriginal=contador/larguraOriginal;
		return alturaOriginal;
	}
}

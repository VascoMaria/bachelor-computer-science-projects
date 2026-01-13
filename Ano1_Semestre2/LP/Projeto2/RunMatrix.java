import java.io.File;
import java.io.FileNotFoundException;
import java.util.InputMismatchException;
import java.util.Scanner;
/**
 * 
 * @author Vasco Maria fc56374
 *
 */
public class RunMatrix {

	public static void main(String[] args) {
		try {
			Scanner sc = new Scanner(new File("inputMatrix1.txt"));
			Scanner sc2 = new Scanner(System.in);
			int linhas = sc.nextInt();
			int colunas = sc.nextInt();
			int[][] matrix1 = new int [linhas][colunas];
			if(!MatrixOperation.isSquare(matrix1)) {
				throw new InputMismatchException("O ficheiro não contem matriz quadrada");
			}
			for(int i=0;i<matrix1.length;i++) {
				for(int j=0;j<matrix1[i].length;j++) {
					if(sc.hasNextInt()) {
						matrix1[i][j]=sc.nextInt();
					}
				}
			}
			System.out.println("Matriz de entrada");
			for(int i=0;i<matrix1.length;i++) {
				for(int j=0;j<matrix1[i].length;j++) {
					System.out.print(matrix1[i][j]+" ");
				} System.out.println();
			}
			if(MatrixOperation.isIdentity(matrix1)) {
				System.out.println("É uma matriz identidade");
			}else {
				System.out.println("Não é uma matriz identidade");
			}
			
			int [][] md;
			System.out.println("Matriz Diagonal");
			md =MatrixOperation.diagonal(matrix1);
			for(int i =0;i<md.length;i++) {
				for(int j =0;j<md[i].length;j++) {
					System.out.print(md[i][j]+" ");
				}System.out.println();
			}
			System.out.println("Diagonal principal");
			int [] vd;
			vd=MatrixOperation.diagonalVector(matrix1);
			for(int i =0;i<vd.length;i++) {
				System.out.print(vd[i]+ " ");
			} System.out.println();
			
			System.out.println("Matriz transposta");
			int [][] mt =MatrixOperation.transpose(matrix1);
			for(int i =0;i<mt.length;i++) {
				for(int j =0;j<mt[i].length;j++) {
					System.out.print(mt[i][j]+" ");
				}System.out.println();
			}
			System.out.print("Soma dos elementos de cada linha: ");
			for(int i=0;i<linhas;i++) {
				System.out.print(MatrixOperation.sumCalculation(matrix1, i, 1)+" ");
			} System.out.println();
			
			System.out.print("Soma dos elementos de cada coluna: ");
			for(int i=0;i<linhas;i++) {
				System.out.print(MatrixOperation.sumCalculation(matrix1, i, 2)+" ");
			}System.out.println();
			
			System.out.println("Soma dos elementos da diagonal: " + MatrixOperation.sumCalculation(matrix1, 0, 3));
			
			{ int index;
			  int scalar;
			
			do {
				System.out.println("Digita o índice de uma linha da matriz entre 0 e "+(linhas-1));
				index = sc2.nextInt();
				System.out.println("Digita agora um inteiro para multiplicar por essa linha.");
				scalar =sc2.nextInt();				
			}while(index<0 || index>=linhas);
			int [][] matrizmulti = MatrixOperation.multiplyLine(matrix1, scalar, index);
			System.out.println("Matriz que resulta da multiplicação da linha pelo o valor inteiro digitado.");
			for(int i =0;i<matrizmulti.length;i++) {
				for(int j =0;j<matrizmulti[i].length;j++) {
					System.out.print(matrizmulti[i][j]+" ");
				} System.out.println();
			 }
			}
			
			int iMaxSum=0;
			for(int i =0;i<linhas;i++) {
				int sumLinhaMaior = MatrixOperation.sumCalculation(matrix1, 0, 1);
				int sum = MatrixOperation.sumCalculation(matrix1, i, 1);
				if(sumLinhaMaior<sum) {
					iMaxSum = i;
				}
			} System.out.println("A linha com índice " +iMaxSum + " tem o valor maximo da soma das linhas");
			
			int max = matrix1[iMaxSum][0];
			for(int i =0;i<matrix1.length;i++) {
				if(max<matrix1[iMaxSum][i]) {
					max = matrix1[iMaxSum][i];
				}				
			} System.out.println("O maximo da linha com indice "+iMaxSum+" é "+max);
			
			int scalar = 1 ;
				if(max == 0) {
				scalar = 1;
				}
				else if(max<0) {
					while (scalar*max < 10) {
						scalar--;
					}
				} else if(max>0) {
					while(scalar*max<10) {
						scalar++;
					}
				}
			
			 int mtMaxSum[][]= MatrixOperation.multiplyLine(matrix1, scalar, iMaxSum);
				int [][] msub = MatrixOperation.subtractLine(mtMaxSum, iMaxSum);
				System.out.println("Matriz apos multiplicação da linha com indice " +iMaxSum+" por "+scalar
						+ " e restantes linhas que foi subtraida a linha com indice "+iMaxSum +" :");
				
				for(int i =0 ; i<msub.length;i++) {
					for(int j =0; j<msub[i].length;j++) {
						System.out.print(msub[i][j]+ (" "));
					} System.out.println();
				}
				System.out.println("O Valor de iMaxSum é "+iMaxSum);
				System.out.println("O Valor de max é "+max);
				System.out.println("O Valor de scalar é "+scalar);
			sc.close();
		} catch (FileNotFoundException e) {
			System.out.println("Ocorreu uma exceção! O ficheiro não existe!");
		}		
		
	}

}

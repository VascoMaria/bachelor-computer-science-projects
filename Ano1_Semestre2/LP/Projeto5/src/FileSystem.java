import java.util.ArrayList;
import java.util.List;

/**
 * 
 * @author Vasco Maria fc56374
 *
 */
	public class FileSystem implements IFileSystem {
		
		public static final String EOL = System.getProperty("line.separator");

		  private static class Node<String> {
			  
			  private  String data;
			  private  List<Node<String>> filhos;
			  
			  /**
			   * Construtor que cria um Nó
			   * 
			   * @param data  descriçao do Nó
			   * @param filhos lista onde se pode colocar os seus filhos 
			   */
			  private Node(String data, List<Node<String>> filhos) {
				  this.data = data;
				  this.filhos = filhos;
				  
			  }
			  
			  /**
			   * 
			   * @return a sua descriçao 
			   */
			  private String getData() {
				  return this.data;
			  }
			  
			  /**
			   * 
			   * @return a sua lista de filhos
			   */
			  private List<Node<String>> getFilhos() {
				  return this.filhos;
			  }
		  }
		
		private final Node<String> root;
		private final List<String> caminhos;
		  
		
		/**
		 * Construtor FileSystem onde se inicia com a root e inicia caminhos que vai conter os varios
		 *  diretorios e ficheiros que existem no FileSystem
		 */
		public FileSystem() {
			root = new Node("/",new ArrayList<String>());
			caminhos = new ArrayList<String>();
			}



		@Override
		/**
		 * Cria um ficheiro no FileSystem() com o nome da string path dividida por "/" e retorna true caso nao exista
		 * um ficheiro com o  nome igual dentro do diretorio a ser criado , caso se existir um ficheiro dentro do 
		 * diretorio a ser criado com o mesmo nome do ficheiro que se quer criar retorna false e nao adiciona ao 
		 * FileSystem()
		 */
		public boolean createFile(String path) {
			String [] caminho1 = path.split("/");
			String [] caminho = new String[caminho1.length-1];
			for(int i = 1 ; i<caminho1.length;i++) {
				caminho[i-1]=caminho1[i];
			}
			Node<String> currentNode = root;
			for(int i =0 ;i<caminho.length;i++) {
				if(currentNode.getFilhos().isEmpty()) {
					currentNode.getFilhos().add(new Node(caminho[i], new ArrayList<String>()));
					currentNode = currentNode.getFilhos().get(0);
					if(i==caminho.length -1  ) {
						caminhos.add(path);
						return true;
					}
					
				}
				else {
					boolean ADD=true;
					for(int j =0 ;j<currentNode.getFilhos().size() && ADD == true;j++) {
						if(currentNode.getFilhos().get(j).getData().equals(caminho[i])) {
							currentNode = currentNode.getFilhos().get(j);
							ADD =false;
						}
					}
					if(ADD == true ) {
						currentNode.getFilhos().add(new Node(caminho[i], new ArrayList<String>()));
						currentNode = currentNode.getFilhos().get(currentNode.getFilhos().size()-1);
						
					}
					else if(i == caminho.length -1 && ADD == false ) {
						return false;
					}
					
					
				}							
			}
			return false;
			
		}

		@Override
		/**
		 * Procura no sistema de ficheiros todos os ficheiros com um nome igual a filename, 
		 * devolvendo uma lista com os seus caminhos absolutos
		 */
		public List<String> find(String filename) {
			List<String> result = new ArrayList();
			recursivo(root, filename, root.getData(), result);	
			return result;	
				
			
		}
		
		/**
		 * Vai adicionando os caminhos que contem o ficheiro filename na lista result usando a recursividade 
		 * 
		 * @param atual vai ser o nó que esta a ser utilizado
		 * @param filename nome do ficheiro que se procura
		 * @param getDatatual string que contem o caminho 
		 * @param result lista onde vai ser adicionado os caminhos absolutos do filename 
		 */
		private void recursivo(Node<String> atual, String filename,String getDatatual,List<String> result){
			StringBuilder sb = new StringBuilder();
			if(atual.getFilhos().size() != 0) {
				
				if(atual.data.equals(filename)) {
					sb.append("/"+filename);
					result.add(sb.toString());
				}
				else {
					if(atual.getData().equals("/")) {
						sb.append(getDatatual);
					}
					else if(getDatatual.equals("/")) {
						sb.append(getDatatual+atual.getData());
					}
					else {
						sb.append(getDatatual+"/"+atual.getData());
					}
					for(int i =0 ; i<atual.getFilhos().size();i++) {
						recursivo(atual.getFilhos().get(i), filename,sb.toString() , result);
					}
				}
			}
			else {
				if(atual.data.equals(filename)) {
					sb.append(getDatatual+"/"+filename);
					result.add(sb.toString());
				}
			}
		}

		
		
		@Override
		/**
		 * Determina se um ficheiro existe ou não num certo caminho devolvendo true se existir ou false se nao 
		 * existir , path vai ser a string colocada com o caminho para se verificar se existe esse ficheiro 
		 */
		public boolean existsFile(String path) {

			String [] caminho1 = path.split("/");
			String [] caminho = new String[caminho1.length-1];
			for(int i = 1 ; i<caminho1.length;i++) {
				caminho[i-1]=caminho1[i];
			}
			Node<String> currentNode = root;
			for(int i =0; i <caminho.length;i++) {
				for(int j =0 ;j<currentNode.getFilhos().size();j++) {
					if(currentNode.getFilhos().get(j).getData().equals(caminho[i]) && i !=caminho.length -1 ) {
						currentNode = currentNode.getFilhos().get(j);				
					}
					else if(currentNode.getFilhos().get(j).getData().equals(caminho[i]) && i==caminho.length -1) {
						return true;
					}
					else {
						return false;
					}
				}	
			}
			return false;
			
			
			
			
			
		}

		@Override
		/**
		 * Remove um ficheiro num certo caminho, devolvendo true quando é 
		 * removido com sucesso,e false caso contrário
		 */
		public boolean removeFile(String path) {
			String [] caminho1 = path.split("/");
			String [] caminho = new String[caminho1.length-1];
			for(int i = 1 ; i<caminho1.length;i++) {
				caminho[i-1]=caminho1[i];
			}
				Node<String> currentNode = root;
				Node<String> lastCurrentNode = root;
				int lastIndex=0;
				for(int i =0; i <caminho.length;i++) {
					for(int j =0 ;j<currentNode.getFilhos().size();j++) {
						if(currentNode.getFilhos().get(j).getData().equals(caminho[i]) && i==caminho.length -1) {
							lastCurrentNode.getFilhos().remove(lastIndex);
							return true;
						}
						else{
							lastCurrentNode=currentNode;
							lastIndex = j;
							currentNode = currentNode.getFilhos().get(j);				
						}
					
					}	
				}
				return false;
			
		}
		
		/**
		 * Devolve uma representação textual do sistema de ficheiros em FileSystem()
		 */
		public String toString() {
			StringBuilder sb = new StringBuilder();
			StringBuilder sb1 = new StringBuilder();
			String [] system1;
			for(int i =0;i<caminhos.size();i++) {
				system1=caminhos.get(i).split("/");
				system1[0]="/";
				for(int j =0;j<system1.length;j++) {
					if(j==0) {
						sb.append(system1[j]+EOL+system1[j]);
					}
					else if (j==1) {
						sb1 =sb1.append("/"+system1[j]);
						sb.append(system1[j]+EOL+sb1.toString());
					}else if(j==system1.length-1) {
						sb1 =sb1.append("/"+system1[j]);
						sb.append("/"+system1[j]+EOL+sb1.toString()+EOL);
						sb1.setLength(0);
					}else  {
						sb1 =sb1.append("/"+system1[j]);
						sb.append("/"+system1[j]+EOL+sb1.toString());
					}
				}
			}
			return sb.toString();
			
		}

}

/**
 * 
 * @author Vasco Maria fc56374
 *
 */
public class Article {

	private String codigo;
	private String descrição;
	private double volume;
	private double peso;
	private int stock;
	
	
	/**
	 *  Article é um contrutor que inicialize os atributos de um novo artigo com os valores
	 * @param codigo do artigo criado
	 * @param descrição do artigo criado
	 * @param volume do artigo criado
	 * @param peso do artigo criado 
	 * @param stock do artigo criado
	 */
	public Article(String codigo, String descrição, double volume, double peso, int stock) {
		this.codigo = codigo;
		this.descrição = descrição;
		this.volume = volume;
		this.peso = peso;
		this.stock = stock;
	}
	/**
	 *  codigo ()
	 * @return o codigo do artigo criado
	 */
	String codigo() {
		return this.codigo;
	}
	/**
	 * descrição() 
	 * @return a descrição do artigo criado
	 */
	String descrição() {
		return this.descrição;
	}
	/**
	 * 
	 * @return o volume do artigo criado
	 */
	double volume() {
		return this.volume;
	}
	/**
	 * peso()
	 * @return o peso do artigo criado
	 */
	double peso() {
		return this.peso;
	}
	/**
	 * removeStock subtrai i ao stock do artigo criado
	 * @param i numero que vai subtrair o stock
	 * @return o stock ja com a 
	 */
	int removeStock(int i) {
		this.stock = this.stock -i;
		return this.stock;
	}
	/**
	 * stock()
	 * @return o stock do artigo criado
	 */
	int stock() {
		return this.stock;
	}
}

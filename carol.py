import requests
import json

# Define variáveis globais
dados = []
page = 1
recorrencia = 0

# Configurar as URLs da API do TMDB
urls = {
    "popularidade_atores": "https://api.themoviedb.org/3/person/popular?language=en-US&page={page}",
    "popularidade_filmes": "https://api.themoviedb.org/3/discover/movie?include_adult=true&include_video=false&language=en-US&page={page}&primary_release_date.gte=2018-01-01&release_date.lte=2023-01-01&sort_by=popularity.desc&with_genres=80%20%7C%2010752&with_origin_country=US&with_original_language=en"
}

# Cabeçalhos da requisição
headers = {
    "accept": "application/json",
    "Authorization": "Bearer eyJhbGciOiJIUzI1NiJ9.eyJhdWQiOiJlMWQzMzMzMWY1ZmM5ZjNhNGZiNWZjMTZiMTJjODliOCIsIm5iZiI6MTcyMTYxMTE1NS4xNDg1NzIsInN1YiI6IjY2OWRiMjhlODRkMGVkMDgxZDhiODNmOCIsInNjb3BlcyI6WyJhcGlfcmVhZCJdLCJ2ZXJzaW9uIjoxfQ.wvzFf3_J-448-nrGTVItuo6KSsVosRMzx67c2fHjgno"
}

# Função para obter dados da API
def reverter_contagem():
    dados = []
    page = 1

def obter_dados(url_template, tipo, campos_desejados, filtro=None):
    while True:
        url = url_template.format(page=page)  # Formata a URL com o número da página atual
        response = requests.get(url, headers=headers)  # Faz a requisição para a API
        if response.status_code == 400:  # Se o status da resposta for 400, saia do loop
            print(f"Página {page} inválida para a URL {url}, iniciando recorrência")
            recorrencia = 1
            break
        response.raise_for_status()  # Levanta uma exceção se a requisição falhar
        data = response.json()  # Converte a resposta em um objeto JSON
        if 'results' in data:
            for item in data['results']:
                if filtro and not filtro(item):
                    continue
                item_filtrado = {campo: item[campo] for campo in campos_desejados if campo in item}
                dados.append(item_filtrado)
            if len(data['results']) == 0:
                recorrencia = 0
                break  # Sai do loop se a página atual não contiver resultados
        else:
            recorrencia = 0
            break  # Sai do loop se não houver mais resultados
        page += 1

    salvar_json_em_partes(dados, prefixo=tipo)  # Salva os dados em arquivos JSON
    return dados, len(dados), page - 1  # Retorna os dados, a quantidade de registros e o número de páginas

# Função para salvar dados em partes (arquivos JSON com até 100 registros cada)
def salvar_json_em_partes(dados, prefixo):
    for i in range(0, len(dados), 100):
        parte_dados = dados[i:i + 100]  # Divide os dados em partes de 100
        with open(f'{prefixo}parte{i // 100 + 1}.json', 'w') as json_file:
            json.dump(parte_dados, json_file, indent=4)  # Salva a parte atual em um arquivo JSON
        print(f'Salvou {len(parte_dados)} registros em {prefixo}parte{i // 100 + 1}.json')

# Função para obter detalhes de filmes usando seus IDs
def obter_detalhes_filmes(ids_filmes):
    detalhes_filmes = []
    for filme_id in ids_filmes:
        url = f"https://api.themoviedb.org/3/movie/{filme_id}?language=en-US"
        response = requests.get(url, headers=headers)
        response.raise_for_status()
        data = response.json()
        item_filtrado = {
            "id": data.get("id"),
            "imdb_id": data.get("imdb_id")
        }
        detalhes_filmes.append(item_filtrado)

    salvar_json_em_partes(detalhes_filmes, prefixo='detalhes_filmes')
    return len(detalhes_filmes)

# Função para filtrar atores por gênero e data de lançamento
def filtro_atores(item):
    known_for = item.get('known_for', [])
    for filme in known_for:
        genre_ids = filme.get('genre_ids', [])
        release_date = filme.get('release_date', '')
        if (80 in genre_ids or 10752 in genre_ids) and '2018-01-01' < release_date < '2023-01-01':
            return True
    return False

# Campos desejados para cada API
campos_filmes = ["id", "popularity"]
campos_atores = ["id", "name", "popularity", "known_for"]

# Coletar dados das duas URLs principais
while recorrencia == 1 or page == 1:
    popularidade_filmes, popularidade_filmes_count, popularidade_filmes_pages = obter_dados(urls["popularidade_filmes"], 'filmes_popularidade', campos_filmes)
    for filme in popularidade_filmes:
        filme['popularidade'] = filme.pop('popularity')
reverter_contagem()

while recorrencia == 1 or page == 1:
    atores_popularidade, popularidade_atores_count, popularidade_atores_pages = obter_dados(urls["popularidade_atores"], 'atores_popularidade', campos_atores, filtro=filtro_atores)
    for ator in atores_popularidade:
        ator['popularidade'] = ator.pop('popularity')
        ator['nomeArtista'] = ator.pop('name')
reverter_contagem()

# Obter IDs dos filmes populares
ids_filmes_populares = [filme['id'] for filme in popularidade_filmes]

# Obter detalhes dos filmes populares
detalhes_filmes_count = obter_detalhes_filmes(ids_filmes_populares)

# Mostrar a quantidade final de páginas e de resultados para cada requisição
print(f"Quantidade de filmes populares: {popularidade_filmes_count} filmes em {popularidade_filmes_pages} páginas")
print(f"Quantidade de atores populares: {popularidade_atores_count} atores em {popularidade_atores_pages} páginas")
print(f"Quantidade de detalhes de filmes obtidos: {detalhes_filmes_count} filmes")

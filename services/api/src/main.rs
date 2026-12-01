use axum::{extract::{Query, State}, routing::get, Json, Router};
use serde::{Deserialize, Serialize};
use std::{env, fs, net::SocketAddr, sync::{Arc, Mutex}};
use tower_http::cors::CorsLayer;

#[derive(Clone, Debug, Serialize, Deserialize)]
struct IndexedDocument {
    url: String,
    title: String,
    description: String,
    domain: String,
    language: String,
    category: Option<String>,
}

#[derive(Clone)]
struct AppState {
    documents: Arc<Vec<IndexedDocument>>,
    crawler_status: Arc<Mutex<String>>,
}

#[derive(Debug, Deserialize)]
struct SearchParams {
    q: String,
    limit: Option<usize>,
    category: Option<String>,
    language: Option<String>,
}

#[derive(Debug, Serialize)]
struct SearchResponse {
    query: String,
    total: usize,
    results: Vec<IndexedDocument>,
    source: &'static str,
}

#[derive(Debug, Serialize)]
struct SuggestionResponse {
    query: String,
    suggestions: Vec<String>,
}

#[derive(Debug, Serialize)]
struct HealthResponse {
    status: &'static str,
    indexed_documents: usize,
}

fn load_documents() -> Vec<IndexedDocument> {
    let path = env::var("TORONGO_INDEX_PATH").unwrap_or_else(|_| "search/index.jsonl".to_string());
    let Ok(content) = fs::read_to_string(path) else {
        return Vec::new();
    };

    content
        .lines()
        .filter_map(|line| serde_json::from_str(line).ok())
        .collect()
}

fn tokens(value: &str) -> Vec<String> {
    value
        .to_lowercase()
        .split(|character: char| !character.is_ascii_alphanumeric())
        .filter(|token| !token.is_empty())
        .map(str::to_string)
        .collect()
}

fn score(document: &IndexedDocument, query_tokens: &[String]) -> usize {
    let searchable = format!("{} {} {} {}", document.title, document.description, document.domain, document.category.as_deref().unwrap_or(""));
    let document_tokens = tokens(&searchable);
    let mut score = 0usize;
    for query_token in query_tokens {
        let occurrences = document_tokens.iter().filter(|token| token.contains(query_token)).count();
        score += occurrences;
        if document.title.to_lowercase().contains(query_token) {
            score += 5;
        }
    }
    score
}

async fn health(State(state): State<Arc<AppState>>) -> Json<HealthResponse> {
    Json(HealthResponse {
        status: "ok",
        indexed_documents: state.documents.len(),
    })
}

async fn search(State(state): State<Arc<AppState>>, Query(params): Query<SearchParams>) -> Json<SearchResponse> {
    let query_tokens = tokens(&params.q);
    let mut ranked: Vec<(usize, IndexedDocument)> = state.documents
        .iter()
        .filter(|document| {
            params.category.as_ref()
                .map(|category| document.category.as_deref().unwrap_or("web") == category)
                .unwrap_or(true)
        })
        .filter(|document| {
            params.language.as_ref()
                .map(|language| document.language.eq_ignore_ascii_case(language))
                .unwrap_or(true)
        })
        .map(|document| (score(document, &query_tokens), document.clone()))
        .filter(|(score, _)| *score > 0)
        .collect();

    ranked.sort_by(|left, right| right.0.cmp(&left.0).then_with(|| left.1.title.cmp(&right.1.title)));
    let limit = params.limit.unwrap_or(20).min(100);
    let results: Vec<IndexedDocument> = ranked.into_iter().take(limit).map(|(_, document)| document).collect();

    Json(SearchResponse {
        query: params.q,
        total: results.len(),
        results,
        source: "torongo-independent-index",
    })
}

async fn suggestions(State(state): State<Arc<AppState>>, Query(params): Query<SearchParams>) -> Json<SuggestionResponse> {
    let query = params.q.trim().to_lowercase();
    let mut suggestions: Vec<String> = state.documents
        .iter()
        .filter(|document| document.title.to_lowercase().contains(&query))
        .map(|document| document.title.clone())
        .collect();
    suggestions.sort();
    suggestions.dedup();
    suggestions.truncate(params.limit.unwrap_or(10).min(20));

    Json(SuggestionResponse { query: params.q, suggestions })
}

async fn crawler_status(State(state): State<Arc<AppState>>) -> Json<serde_json::Value> {
    let status = state.crawler_status.lock().unwrap_or_else(|error| error.into_inner()).clone();
    Json(serde_json::json!({ "status": status }))
}

async fn crawler_action(State(state): State<Arc<AppState>>, axum::extract::Path(action): axum::extract::Path<String>) -> Json<serde_json::Value> {
    let next = match action.as_str() {
        "start" | "resume" => "running",
        "pause" => "paused",
        "stop" => "stopped",
        _ => "invalid",
    };
    if next == "invalid" {
        return Json(serde_json::json!({ "ok": false, "error": "unsupported crawler action" }));
    }
    *state.crawler_status.lock().unwrap_or_else(|error| error.into_inner()) = next.to_string();
    Json(serde_json::json!({ "ok": true, "status": next }))
}

async fn related(State(state): State<Arc<AppState>>, Query(params): Query<SearchParams>) -> Json<Vec<String>> {
    let query_tokens = tokens(&params.q);
    let mut related: Vec<String> = state.documents
        .iter()
        .filter(|document| score(document, &query_tokens) > 0)
        .map(|document| document.title.clone())
        .take(params.limit.unwrap_or(10).min(20))
        .collect();
    related.dedup();
    Json(related)
}

async fn category_search(State(state): State<Arc<AppState>>, Query(mut params): Query<SearchParams>, category: axum::extract::Path<String>) -> Json<SearchResponse> {
    params.category = Some(category.0);
    search(State(state), Query(params)).await
}

#[tokio::main]
async fn main() {
    let state = Arc::new(AppState {
        documents: Arc::new(load_documents()),
        crawler_status: Arc::new(Mutex::new("stopped".to_string())),
    });

    let app = Router::new()
        .route("/api/v1/health", get(health))
        .route("/api/v1/search", get(search))
        .route("/api/v1/suggestions", get(suggestions))
        .route("/api/v1/autocomplete", get(suggestions))
        .route("/api/v1/search/related", get(related))
        .route("/api/v1/admin/crawler/status", get(crawler_status))
        .route("/api/v1/admin/crawler/{action}", axum::routing::post(crawler_action))
        .route("/api/v1/search/{category}", get(category_search))
        .with_state(state)
        .layer(CorsLayer::permissive());

    let address: SocketAddr = "127.0.0.1:8080".parse().expect("valid bind address");
    println!("TORONGO Search API listening on http://{}", address);
    let listener = tokio::net::TcpListener::bind(address).await.expect("failed to bind API listener");
    axum::serve(listener, app).await.expect("search API server failed");
}

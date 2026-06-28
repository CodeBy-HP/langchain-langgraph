# 08 - AI/ML: Bedrock and SageMaker

## Amazon Bedrock

Amazon Bedrock is a managed service for building generative AI applications using foundation models. It lets you use models from AWS and third-party providers through APIs without managing model infrastructure.

## Bedrock Concepts

- Foundation model: large model for text, image, embeddings, or multimodal tasks.
- Inference: sending prompt/input and receiving model output.
- Embeddings: vector representations used for semantic search/RAG.
- Knowledge Bases for Bedrock: managed retrieval augmented generation over your data sources.
- Agents for Bedrock: orchestrate model reasoning with tools/APIs.
- Guardrails: safety controls for model inputs and outputs.
- Model customization: fine-tuning or continued pre-training where supported.

## Practical Bedrock Architecture

Common RAG flow:

1. Store documents in S3.
2. Split documents into chunks.
3. Create embeddings using a Bedrock embedding model.
4. Store vectors in a vector database such as OpenSearch Serverless, Aurora PostgreSQL pgvector, or another supported store.
5. User asks a question.
6. Retrieve relevant chunks.
7. Send context plus question to a foundation model.
8. Return answer with citations.

## Bedrock Interview Points

- Bedrock is serverless from the user perspective.
- You call models through AWS APIs.
- Use IAM to control access.
- Use VPC/private connectivity options where required by enterprise architecture.
- Use guardrails and logging/monitoring for safety and operations.
- Use prompt engineering, RAG, and evaluation before fine-tuning.

## SageMaker

Amazon SageMaker is a managed ML platform for building, training, deploying, and monitoring ML models.

## SageMaker Concepts

- Notebook/Studio: development environment.
- Processing job: data processing.
- Training job: model training on managed infrastructure.
- Model artifact: trained model output, usually in S3.
- Endpoint: real-time inference hosting.
- Batch transform: offline batch inference.
- Feature Store: store and share ML features.
- Model Registry: version and approve models.
- Pipelines: ML workflow orchestration.
- Model Monitor: monitor deployed models.

## Bedrock vs SageMaker

Use Bedrock when you want managed foundation models and generative AI APIs without training infrastructure.

Use SageMaker when you need custom ML training, bring-your-own-model, full MLOps lifecycle, custom endpoints, batch inference, and model monitoring.

## Cross Questions

Q: How would you build a chatbot on AWS?
A: API Gateway or ALB frontend, Lambda/container backend, Bedrock model, Knowledge Base or custom RAG over S3 data, DynamoDB for conversation state, CloudWatch logs, IAM roles, and guardrails.

Q: When fine-tune vs RAG?
A: Use RAG when answer needs private/fresh knowledge. Fine-tune when you need behavior/style/task adaptation and have quality training data.

Q: SageMaker endpoint is expensive. What can you do?
A: Use autoscaling, serverless inference if suitable, async inference, batch transform, smaller instance/model, multi-model endpoints, or shut down idle endpoints.

Official references:

- https://docs.aws.amazon.com/bedrock/latest/userguide/what-is-bedrock.html
- https://docs.aws.amazon.com/bedrock/latest/userguide/knowledge-base.html
- https://docs.aws.amazon.com/sagemaker/latest/dg/whatis.html
